// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/week_budget_activity.hpp"
#include "activity/linked_consoles_activity.hpp"

#include <algorithm>
#include <format>

#include "action/component_flow.hpp"
#include "action/components_setup.hpp"
#include "action/play_data.hpp"
#include "action/settings_facts.hpp"
#include "action/week_budget_flow.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/week_start.hpp"
#include "util/klog.hpp"
#include "view/setting_help.hpp"

using namespace aurore::literals;

namespace
{
// The quick budgets, in minutes: the picker's rows after "Off".
const std::vector<uint16_t> QUICK = { 180, 300, 420, 600 };

std::string hours_text(int minutes)
{
    return ui::fmt_played((uint16_t)std::min(minutes, 24 * 60));
}

// A week budget can pass a day: "12 h" rather than "24 h 0".
std::string budget_text(int minutes)
{
    if (minutes <= 0) return "playguard/common/off"_i18n;
    if (minutes < 24 * 60) return ui::fmt_played((uint16_t)minutes);
    return std::format("{} h{}", minutes / 60, minutes % 60 ? std::format(" {:02}", minutes % 60) : "");
}
}   // namespace

void WeekBudgetActivity::onContentAvailable()
{
    linked_screens::shared_line(*this);
    klog::debug("week_budget", "WeekBudgetActivity: opened");
    status->setSingleLine(false);
    lowered->setSingleLine(false);
    budget->registerClickAction([this](aurore::View*) {
        klog::debug("week_budget", "tap: budget");
        if (ui::refuse_read_only()) return true;
        this->pick_budget();
        return true;
    });
    agent->setDetailText(ui::opens());
    agent->registerClickAction([](aurore::View*) {
        klog::debug("week_budget", "tap: install the agent");
        components_setup::install();
        component_flow::open();
        return true;
    });
    setting_help::attach(budget.getView(), "playguard/help/week_budget");
    this->play_listener = play_data::listen([this]() { this->refresh(); });
    if (!play_data::fresh("", std::chrono::minutes(5)) && !play_data::busy("")) play_data::fetch(nullptr);
    this->refresh();
}

void WeekBudgetActivity::onResume()
{
    aurore::Activity::onResume();
    this->refresh();   // back from the components' screen, the agent may be there
}

WeekBudgetActivity::~WeekBudgetActivity()
{
    play_data::unlisten(this->play_listener);
}

void WeekBudgetActivity::pick_budget()
{
    const week_budget_flow::Status st = week_budget_flow::status(this->pt);
    std::vector<std::string> options = { "playguard/common/off"_i18n };
    int selected = 0;
    // Without the agent nothing holds the week: only what is set, or off.
    const std::vector<uint16_t> quick = settings_rules::week_limit_choices(QUICK, st.budget_min, this->facts);
    for (size_t i = 0; i < quick.size(); i++) {
        options.push_back(budget_text(quick[i]));
        if (st.budget_min == quick[i]) selected = (int)i + 1;
    }
    const int custom = this->facts.agent ? (int)options.size() : -1;
    if (this->facts.agent) options.push_back("playguard/play_timer/perday/pick_minutes"_i18n);
    if (st.budget_min > 0 && selected == 0) selected = custom;
    ui::pick("playguard/week_budget/pick"_i18n, options, selected, [this, st, custom, quick](int index) {
        auto set = [this, st](uint16_t minutes) {
            klog::info("week_budget", "budget chosen: {} min (was {})", minutes, st.budget_min);
            week_budget_flow::set_budget(this->pt, minutes, [this]() { this->refresh(); });
        };
        if (index == 0) set(0);
        else if (index == custom)
            ui::prompt_minutes("playguard/week_budget/pick"_i18n, st.budget_min ? st.budget_min : QUICK[1], [set](uint16_t v) { set(v); });
        else if (quick[index - 1] != st.budget_min) set(quick[index - 1]);
    });
}

void WeekBudgetActivity::refresh()
{
    klog::verbose("week_budget", "WeekBudgetActivity: refresh");
    pctl_play_timer_query(&this->pt);
    const bool writable = this->pt.fw_supported && !app::read_only();
    ui::show_writable(budget, writable);
    const week_budget_flow::Status st = week_budget_flow::status(this->pt);
    klog::debug("week_budget", "status: budget {} min, plan {}, played ok {}, writable {}", st.budget_min,
                st.plan.active ? "active" : "inactive", st.played_ok, writable);
    ui::set_detail(budget, budget_text(st.budget_min));
    this->facts = {};
    settings_facts::agent(this->facts);
    const settings_rules::Agent works = settings_rules::agent_state(st.budget_min > 0, this->facts);
    const bool alone = works != settings_rules::Agent::Works;
    ui::set_visible(agent.getView(), alone);
    status->setThemeColor("textColor", alone ? "cadran/amber" : "cadran/text2");
    if (alone) {
        // Kept as it is, and nothing carries it out: said, with the way to put it right.
        klog::info("week_budget", "the agent is not installed: {} min a week set, not applied", st.budget_min);
        ui::set_text(status, "playguard/week_budget/blocked_agent"_i18n);
        ui::set_text(lowered, "");
        ui::set_visible(lowered.getView(), false);
        return;
    }

    const auto& p = st.plan;
    if (!p.active || !st.played_ok) {
        ui::set_text(status, st.budget_min > 0 ? "cadran/common/unavailable"_i18n : "playguard/week_budget/status_off"_i18n);
        ui::set_text(lowered, "");
        ui::set_visible(lowered.getView(), false);
        return;
    }
    // "3 h 10 sur 5 h cette semaine · il reste 1 h 50", or what stops play.
    const int played = (int)(p.played_week_s / 60);
    std::string text = aurore::getStr("playguard/week_budget/status", budget_text(played), budget_text(st.budget_min));
    text += "\n" + (p.exhausted
        ? aurore::getStr("playguard/week_budget/none_left", ui::day_name(st.first_day))
        : aurore::getStr("playguard/week_budget/left", budget_text(p.left_min)));
    ui::set_text(status, text);

    // The days the budget lowers: "Thu: 40 min instead of 1 h".
    std::string days;
    for (int i = 0; i < 7; i++) {
        const int d = week_start::day_at(i, st.first_day);
        if (!p.lowered[d]) continue;
        days += (days.empty() ? "" : "\n") + aurore::getStr("playguard/week_budget/lowered_day", ui::day_name(d),
                                                            hours_text(p.effective[d]), hours_text(st.nominal[d]));
    }
    ui::set_text(lowered, days);
    ui::set_visible(lowered.getView(), !days.empty());
}
