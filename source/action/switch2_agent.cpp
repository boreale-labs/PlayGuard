// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/switch2_agent.hpp"

#include <aurore.hpp>
#include <memory>
#include <utility>

#include "action/agent_plugin_flow.hpp"
#include "action/components_setup.hpp"
#include "action/pin_lock.hpp"
#include "core/console_info.h"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "util/sync_files.hpp"

using namespace aurore::literals;

namespace switch2_agent
{

namespace
{
using settings_lines::Line;
using settings_lines::Lines;

agent_plugin_flow::Kaihen kaihen()
{
    switch (console_kaihen_support_read()) {
    case ConsoleKaihen_Old: return agent_plugin_flow::Kaihen::Old;
    case ConsoleKaihen_Restart: return agent_plugin_flow::Kaihen::Restart;
    default: return agent_plugin_flow::Kaihen::Ok;
    }
}

// agent.conf's notify. The words are written first, so the first card already
// has them; the agent reads agent.conf again by its date.
void set_cards(const std::shared_ptr<sync_files::AgentSettings>& shown, bool on)
{
    if (sync_files::agent_written_by_newer()) return ui::info("playguard/sync/agent_newer"_i18n);
    if (!pin_lock::allow_change()) return ui::notify(pin_lock::refusal_text());
    klog::info("agent", "Switch 2: cards on the screen turned {}", on ? "on" : "off");
    if (on) write_card_words();
    sync_files::AgentSettings next = sync_files::load_agent();
    next.notify = on;
    *shown      = next;
    ui::write_later("agent.conf", [next]() {
        std::string error;
        if (sync_files::save_agent(next, &error)) return;
        klog::error("agent", "Switch 2: agent.conf not saved: {}", error);
        aurore::sync([error]() { ui::error("playguard/sync/save_err"_i18n + " — " + error); });
    }, "agent.conf");
}

Line cards_line()
{
    const auto shown = std::make_shared<sync_files::AgentSettings>(sync_files::load_agent());
    Line       line  = settings_lines::toggle(
        "s2_cards", "bell", "playguard/agent2/cards"_i18n, [shown]() { return shown->notify; },
        [shown](bool on) { set_cards(shown, on); });
    line.help       = "playguard/help/agent_cards";
    line.help_title = "playguard/agent2/cards"_i18n;
    line.applies    = []() { return agent_plugin_flow::installed(); };
    return line;
}

// The kit's screen asks these of PlayGuard; given again each time, so a
// summary read before the screen opens has them too.
void set_app()
{
    agent_plugin_flow::App app;
    app.kaihen    = kaihen;
    app.release   = hen_release;
    app.lines     = []() { return Lines { cards_line() }; };
    app.installed = []() {
        if (sync_files::load_agent().notify) write_card_words();
    };
    agent_plugin_flow::set_app(std::move(app));
}
}   // namespace

void write_card_words()
{
    // "{}" stays in the text: the agent puts the minutes there.
    const sync_files::CardWords words {
        "playguard/agent2/card_title"_i18n,
        aurore::getStr("playguard/agent2/card_warning", std::string("{}")),
        "playguard/agent2/card_title"_i18n,
        aurore::getStr("playguard/agent2/card_added", std::string("{}")),
        "playguard/agent2/card_title"_i18n,
        "playguard/agent2/card_limit"_i18n,
        "playguard/agent2/card_bedtime"_i18n,
    };
    ui::write_later("agent-cards.txt", [words]() {
        std::string error;
        if (!sync_files::save_cards_words(words, &error))
            klog::warn("agent", "Switch 2: the cards keep their words: {}", error);
    }, "agent-cards.txt");
}

std::string hen_release()
{
    // Read once: the release only changes with a restart.
    static const std::string text = []() -> std::string {
        ConsoleLive live;
        console_live_init(&live);
        console_live_read(&live);
        if (!live.kaihen[0]) return "—";
        const std::string fork = live.kaihen_fork;
        if (fork == "sean") return std::string(live.kaihen) + " (Sean)";
        if (fork == "okaihen" || fork == "ouncebrew") return std::string(live.kaihen) + " (" + fork + ")";
        return aurore::getStr("playguard/agent2/unknown_fork", std::string(live.kaihen));
    }();
    return text;
}

std::string summary()
{
    set_app();
    return agent_plugin_flow::summary();
}

bool kaihen_todo()
{
    set_app();
    return agent_plugin_flow::kaihen_todo();
}

bool installed()
{
    set_app();
    return agent_plugin_flow::installed();
}

void open()
{
    // The screen's hooks (hold, PIN, history) before anything it does.
    components_setup::install();
    set_app();
    agent_plugin_flow::open();
}

}   // namespace switch2_agent
