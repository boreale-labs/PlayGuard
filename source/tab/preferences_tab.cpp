// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "action/settings_facts.hpp"
#include "app.hpp"
#include "action/games_logic.hpp"
#include "tab/preferences_tab.hpp"

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <format>
#include <functional>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "action/notices.hpp"
#include "action/pin_lock.hpp"
#include "action/sidebar_logic.hpp"
#include "action/week_budget_flow.hpp"
#include "activity/main_activity.hpp"
#include "activity/prefs_screens.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;
using settings_lines::Line;
using settings_lines::Lines;

namespace
{
std::string tab_name(const std::string& tab)
{
    return aurore::getStr("playguard/tabs/" + tab);
}

int start_index()
{
    for (size_t i = 0; i < std::size(config::START_TABS); i++)
        if (config::get().start_tab == config::START_TABS[i]) return (int)i;
    return 0;
}

std::string start_name() { return tab_name(config::START_TABS[start_index()]); }
std::string week_start_name() { return ui::day_name(ui::week_first()); }
std::string games_order_name()
{
    const auto order = games_logic::order_of_word(config::get().games_order);
    return aurore::getStr(std::format("playguard/library/orders/{}", games_logic::ORDER_WORDS[static_cast<int>(order)]));
}

// The two switches of the intro and the shared look live in PlayGuard's config.
prefs_rows::Hooks prefs_hooks()
{
    prefs_rows::Hooks h;
    h.intro = []() { return config::get().intro; };
    h.set_intro = [](bool on) {
        klog::info("tab", "prefs: intro {} -> {}", config::get().intro, on);
        config::get().intro = on;
        ui::save_config();
    };
    h.look_shared = []() { return config::get().look_shared; };
    // The language, theme, text size and effects shared with the other
    // Boréale homebrews (action/shared_look): turned on, PlayGuard's become
    // theirs at their next start.
    h.set_look_shared = [](bool on) {
        klog::info("tab", "prefs: shared look {} -> {}", config::get().look_shared, on);
        config::get().look_shared = on;
        ui::save_prefs();
    };
    return h;
}

// Language and calendar. The week's first day: the days of the play timer, the week of
// the hours and the bedtime runs start there. Until one is chosen it is the language's.
Lines calendar_lines()
{
    return { settings_lines::value("pf_week_start", "calendar", "playguard/prefs/week_start"_i18n, week_start_name, [](std::function<void()> after) {
        std::vector<std::string> labels;
        for (int d = 0; d < 7; d++) labels.push_back(ui::day_name(d));
        ui::pick("playguard/prefs/week_start"_i18n, labels, ui::week_first(), [after = std::move(after)](int d) {
            if (!week_budget_flow::move_week(d)) return;
            klog::info("tab", "prefs: week start {} -> {}", config::get().week_start, d);
            config::get().week_start = d;
            ui::save_config();
            after();
        });
    }) };
}

// At start-up: the child screen, or the tab PlayGuard opens on (kept, and not shown, while
// the child screen comes first).
Lines start_lines()
{
    Line child = settings_lines::toggle("pf_start_child", "timer", "playguard/prefs/start_child"_i18n, []() { return config::get().start_child; }, [](bool on) {
        // Off, PlayGuard opens on the parent's screens.
        if (!on && !pin_lock::allow_change()) return ui::refuse(pin_lock::refusal_text());
        klog::info("tab", "prefs: start on the child {} -> {}", config::get().start_child, on);
        config::get().start_child = on;
        ui::save_config();
    });
    child.help = "playguard/help/start_child";
    Line tab = settings_lines::value("pf_start_tab", "home", "playguard/tiles/start_tab"_i18n, start_name, [](std::function<void()> after) {
        std::vector<std::string> labels;
        for (const char* t : config::START_TABS) labels.push_back(tab_name(t));
        // Each tab's icon, as the sidebar draws it.
        std::vector<std::string> icons;
        for (int i = 0; i < (int)labels.size(); i++) icons.emplace_back(ui::tab::icon(ui::tab::of(i)));
        ui::pick_grid("playguard/tools/start_tab"_i18n, labels, icons, start_index(), [after = std::move(after)](int i) {
            klog::info("tab", "prefs: start tab '{}' -> '{}'", config::get().start_tab, config::START_TABS[i]);
            config::get().start_tab = config::START_TABS[i];
            ui::save_config();
            after();
        });
    });
    tab.applies = []() { return !config::get().start_child; };
    // The order Activity › All games opens in.
    Line order = settings_lines::value("pf_games_order", "activity", "playguard/library/default_order"_i18n, games_order_name, [](std::function<void()> after) {
        std::vector<std::string> labels;
        for (const char* word : games_logic::ORDER_WORDS) labels.push_back(aurore::getStr(std::format("playguard/library/orders/{}", word)));
        const int now = static_cast<int>(games_logic::order_of_word(config::get().games_order));
        ui::pick("playguard/library/default_order"_i18n, labels, now, [after = std::move(after)](int i) {
            klog::info("tab", "prefs: games order '{}' -> '{}'", config::get().games_order, games_logic::ORDER_WORDS[i]);
            config::get().games_order = games_logic::ORDER_WORDS[i];
            ui::save_config();
            after();
        });
    });
    return { child, tab, order };
}

// A notification kind of the bell (action/notices): its switch, saved at once.
Line notice_line(const char* id, const char* icon, const std::string& title, bool config::Config::*field)
{
    return settings_lines::toggle(id, icon, title, [field]() { return config::get().*field; }, [field](bool on) {
        config::get().*field = on;
        ui::save_config();
        notices::apply_preferences();
    });
}

Lines notice_lines()
{
    settings_lines::Line system = notice_line("pf_notices_system", "chip", "playguard/prefs/notices_system"_i18n, &config::Config::notices_system);
    system.applies = []() { return settings_facts::on_this_model(settings_rules::Setting::SystemNotices); };   // no system release followed there
    return { system,
             notice_line("pf_notices_summary", "calendar", "playguard/prefs/notices_summary"_i18n, &config::Config::notices_summary),
             notice_line("pf_notices_reminders", "bell", "playguard/prefs/notices_reminders"_i18n, &config::Config::notices_reminders) };
}

// The sidebar's tabs (config hidden_tabs): each one shown or hidden, at once. They keep
// their data, and the bell still counts what they hold.
Lines tab_lines()
{
    static constexpr const char* ICONS[] = { "activity", "timer", "shield", "gamepad", "server", "save", "info" };
    static_assert(std::size(ICONS) == std::size(config::HIDEABLE_TABS), "an icon for each tab that can be hidden");
    Lines out;
    for (size_t i = 0; i < std::size(config::HIDEABLE_TABS); i++) {
        const std::string name = config::HIDEABLE_TABS[i];
        out.push_back(settings_lines::toggle(std::format("pf_tab_{}", name), ICONS[i], tab_name(name), [name]() { return !sidebar_logic::is_hidden(config::get().hidden_tabs, name); }, [name](bool shown) {
            klog::info("tab", "prefs: sidebar tab '{}' {}", name, shown ? "shown" : "hidden");
            config::get().hidden_tabs = sidebar_logic::set_hidden(MainActivity::SIDEBAR, config::get().hidden_tabs, name, !shown);
            klog::debug("tab", "prefs: {} tab(s) hidden", config::get().hidden_tabs.size());
            ui::save_config();
            MainActivity::apply_hidden_tabs();
        }));
    }
    // Once for all of them, on the first.
    out.front().help       = "playguard/help/tabs";
    out.front().help_title = "playguard/prefs/section_tabs"_i18n;
    return out;
}

Lines menu()
{
    prefs_screens::App app;
    app.hooks         = prefs_hooks();
    app.calendar      = calendar_lines;
    app.start         = start_lines;
    app.notices       = notice_lines;
    app.tabs          = tab_lines;
    app.calendar_says = week_start_name;
    app.start_says    = []() { return config::get().start_child ? "playguard/prefs/start_child_short"_i18n : start_name(); };
    return prefs_screens::menu(std::move(app));
}
}   // namespace

PreferencesTab::PreferencesTab()
    : TabBase("xml/tab/preferences.xml", false), list(this), rows(this->list.content(), menu())
{
    rows.set_on_change(this->refresher());
    this->list.apply(rows.icons());
}

void PreferencesTab::refresh()
{
    const auto& cfg = config::get();
    klog::verbose("tab", "prefs: refresh (start tab {}, on the child {}, week start {})", cfg.start_tab, cfg.start_child, cfg.week_start);
    rows.refresh();
    this->list.sync();
    cadran::set_pill("");
}

aurore::View* PreferencesTab::create()
{
    return new PreferencesTab();
}
