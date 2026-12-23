// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/home_tiles.hpp"

#include <algorithm>
#include <utility>

#include "action/message_flow.hpp"
#include "action/notices.hpp"
#include "action/play_data.hpp"
#include "action/pt_logic.hpp"
#include "action/sidebar_logic.hpp"
#include "app.hpp"
#include "tab/clock_tab.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"

using namespace aurore::literals;

namespace home_tiles
{

namespace
{
using mosaic_home::Says;
using mosaic_home::StageSays;
using mosaic_home::Tile;
using mosaic_home::Tone;
using Now = std::shared_ptr<const overview::Reading>;

bool shown(const std::string& tab)
{
    return !sidebar_logic::is_hidden(config::get().hidden_tabs, tab);
}

std::string tab_name(const std::string& tab)
{
    return aurore::getStr("playguard/tabs/" + tab);
}

// Text larger than its normal size, chosen or on a TV: words the tiles have no room for are left out.
bool larger_text()
{
    return aurore::Application::getTextScale() > 1.0f;
}

// What A does on Today: the first thing a parent comes for, on its own button there.
struct Offer
{
    std::string text;   // "" for none: Today, on its first button
    std::string icon;
    std::string row;
};

Offer today_offer(const overview::Reading& now)
{
    if (app::read_only()) return {};
    if (now.unlocked) return { "playguard/security/banner_action"_i18n, "unlock", "dash_relock" };
    if (now.pt.fw_supported && now.pt.valid && !pt_configured(now.pt.block)) return { "playguard/cadran/today/setup"_i18n, "timer", "dash_setup" };
    if (pt_logic::can_add_extra_time(now.pt, ui::today_weekday(), false)) return { "playguard/cadran/today/extra"_i18n, "plus", "dash_chips" };
    return {};
}

StageSays today_says(const overview::Reading& now)
{
    using Ring = pt_logic::RingState;
    const Offer offer = today_offer(now);
    StageSays says;
    says.offer = offer.text;
    says.icon  = offer.icon;
    if (!now.pt.fw_supported) {
        says.note = "playguard/play_timer/fw_too_old_short"_i18n;
        return says;
    }
    const Ring ring = pt_logic::ring_state(now.pt, ui::today_weekday(), now.unlocked);
    const overview::RingWords words = overview::ring_words(now.pt, ring);
    const auto part_of = [&ring](int played) { return ring.limit > 0 ? std::min(1.0f, (float)std::max(0, played) / (float)ring.limit) : 1.0f; };
    says.figure = words.value;
    says.note   = words.caption;
    switch (ring.kind) {
        case Ring::COUNTING:
            says.note = aurore::getStr("playguard/home/left_of", ui::fmt_limit(ring.limit));
            says.part = part_of(ring.played);
            if (says.part >= 1) says.tone = Tone::WARN;
            break;
        case Ring::TIME_UP:
            says.part = 1;
            says.tone = Tone::WARN;
            break;
        case Ring::ON_HOLD: says.part = 0; break;
        case Ring::IDLE:
            // No game counted yet by the timer: the log's figure, marked as an estimate
            says.part = now.log.ok ? part_of(now.log.played_min) : 0;
            if (now.log.ok) says.note = "≈ " + aurore::getStr("playguard/dashboard/gauge_known", ui::fmt_played(now.log.played_min), ui::fmt_limit(ring.limit));
            break;
        case Ring::FREE:
            says.figure = now.log.ok ? ui::fmt_played(now.log.played_min) : "";
            says.note   = now.log.ok ? "playguard/home/free_played"_i18n : "playguard/dashboard/gauge_none"_i18n;
            break;
        case Ring::NO_PLAY:
            says.figure.clear();
            says.note = ring.unlocked ? "playguard/cadran/today/head_unlocked_no_play"_i18n : "playguard/cadran/today/head_no_play"_i18n;
            break;
        case Ring::UNKNOWN:
            says.figure.clear();
            says.note = "playguard/dashboard/gauge_unknown"_i18n;
            break;
    }
    return says;
}

// The accounts that played over the last 7 days, the most first: two names, and how many more.
std::string who_played()
{
    const auto days = play_data::account_days();
    if (!days || !days->known) return "";
    std::vector<std::pair<uint64_t, std::string>> all;
    for (const PlayLogAccountDays& row : days->shared) {
        uint64_t total = 0;
        for (const uint32_t day : row.day_s) total += day;
        if (total < 60) continue;
        for (const PlayAccount& account : play_data::accounts())
            if (account.uid[0] == row.uid[0] && account.uid[1] == row.uid[1]) all.emplace_back(total, account.nickname);
    }
    std::ranges::stable_sort(all, [](const auto& a, const auto& b) { return a.first > b.first; });
    std::string names;
    for (size_t i = 0; i < std::min<size_t>(2, all.size()); i++) names += (i ? ", " : "") + all[i].second;
    if (all.size() > 2) names += " +" + std::to_string(all.size() - 2);
    return names;
}

std::string today_limit(const PtState& pt)
{
    if (!pt.fw_supported || !pt.valid) return "";
    const int      today = ui::today_weekday();
    const uint16_t limit = pt.day_min[today];
    const bool     free  = limit == PT_DAY_NOLIMIT || !pt_configured(pt.block);
    return aurore::getStr("playguard/cadran/today/kicker_short", ui::day_name(today),
                          free         ? "playguard/cadran/today/free"_i18n
                          : limit == 0 ? "playguard/cadran/today/no_play"_i18n
                                       : ui::fmt_limit(limit));
}

// The language on screen, also when the console's is followed, without its
// place: "Français" for "Français (France)".
std::string language_spoken()
{
    std::string code = ui::prefs().language;
    if (code == "system") code = aurore::Application::getLocale();
    if (std::ranges::find(ui::LANGUAGES, code) == std::end(ui::LANGUAGES)) return ui::language_name(true);
    const std::string name = aurore::getStr("cadran/tools/languages/" + code);
    return name.substr(0, name.find(" ("));
}

// What a tile says: what its tab has to do, as the sidebar's badge counts it, else its state.
Says state_or_to_do(const std::string& tab, std::string state)
{
    if (const int count = notices::tab_count(tab); count > 0) return { aurore::getStr("playguard/home/to_check", count), Tone::WARN };
    return { std::move(state) };
}

mosaic_home::Status status(const overview::Reading& now)
{
    // As the header's pill says it over the sidebar (screen_hooks)
    if (ui::known_paused()) return { "playguard/cadran/pill/paused"_i18n, Tone::ACCENT };
    if (now.unlocked) return { "playguard/notices/unlocked"_i18n, Tone::WARN };
    if (app::read_only()) return { "cadran/pill/read_only"_i18n, Tone::WARN };
    if (!now.status.restriction_enabled_ok) return {};
    if (now.status.restriction_enabled) return { "playguard/cadran/pill/pc_on"_i18n, Tone::ACCENT };
    return { "playguard/cadran/today/pc_title"_i18n + " · " + "playguard/cadran/pill/pc_off"_i18n, Tone::DANGER };
}

mosaic_home::Shortcut shortcut(const std::string& tab, const std::string& icon, int position)
{
    return { tab, icon,
             [tab]() {
                 const int count = notices::tab_count(tab);
                 return mosaic_home::ShortcutSays{ tab_name(tab), count > 0 ? aurore::getStr("playguard/home/to_check", count) : "" };
             },
             [position]() { ui::open_tab(position); } };
}
// Where a server's message shows: in place of the header, as the tiles leave
// no room for both.
class MessagePlace : public aurore::Box
{
  public:
    explicit MessagePlace(aurore::Box& home) : aurore::Box(aurore::Axis::COLUMN), slot(message_flow::slot())
    {
        aurore::View* mark = home.getView("cadran_mark");
        this->header       = mark ? mark->getParent() : nullptr;
        this->setAlignItems(aurore::AlignItems::STRETCH);
        this->setShrink(0);
        this->slot->setMargins(aurore::dp(EDGE), aurore::dp(SIDES), 0, aurore::dp(SIDES));
        this->addView(this->slot);
    }

    // The slot fills and empties by itself
    void onLayout() override
    {
        aurore::Box::onLayout();
        if (!this->header) return;
        const auto wanted = this->slot->getVisibility() == aurore::Visibility::VISIBLE ? aurore::Visibility::GONE : aurore::Visibility::VISIBLE;
        const bool tall = wanted == aurore::Visibility::GONE && this->slot->getHeight() > aurore::dp(TALL);
        if (this->header->getVisibility() == wanted && !tall) return;
        aurore::sync([this, alive = std::weak_ptr<bool>(this->alive), wanted, tall]() {
            if (alive.expired()) return;
            this->header->setVisibility(wanted);
            // One with a picture keeps the shortcuts clear of the bottom bar
            if (!tall || this->slot->getChildren().empty()) return;
            auto* card = dynamic_cast<aurore::Box*>(this->slot->getChildren().front());
            if (!card || card == this->tightened) return;
            this->tightened = card;
            card->setPaddingTop(aurore::dp(TIGHT));
            card->setPaddingBottom(aurore::dp(TIGHT));
        });
    }

  private:
    static constexpr float SIDES = 44, EDGE = 8;     // MosaicHome's sides
    static constexpr float TALL = 92, TIGHT = 9;

    aurore::Box*          slot;
    aurore::View*         header = nullptr;
    const aurore::View*   tightened = nullptr;   // compared, never read
    std::shared_ptr<bool> alive  = std::make_shared<bool>(true);
};
}   // namespace

mosaic_home::MosaicHome* make(Now now)
{
    mosaic_home::Setup setup;
    // The house on the lake, as the website opens (tools/home_landscape.py)
    setup.landscape = { { "img/home/sky_dark.jpg", "img/home/sky_light.jpg", 0, 0, 1280, 620 },
                        { "img/home/house_dark.png", "img/home/house_light.png", 440, 300, 400, 190 } };
    setup.stage = { "dashboard", tab_name("dashboard"), [now]() { return today_says(*now); },
                    [now]() { ui::open_tab(ui::tab::dashboard, today_offer(*now).row); } };
    const auto add = [&setup](const char* id, const char* icon, int position, std::function<Says()> says) {
        if (shown(id)) setup.tiles.push_back({ id, tab_name(id), icon, std::move(says), [position]() { ui::open_tab(position); } });
    };
    add("activity", "activity", ui::tab::activity, []() { return state_or_to_do("activity", who_played()); });
    add("play_timer", "timer", ui::tab::play_timer, [now]() { return state_or_to_do("play_timer", today_limit(now->pt)); });
    add("restrictions", "shield", ui::tab::restrictions, [now]() {
        const PctlStatus& s = now->status;
        return state_or_to_do("restrictions", s.safety_level_ok ? ui::level_name(s.safety_level) : "");
    });
    add("security", "lock", ui::tab::security, [now]() {
        if (!now->status.pin_length_ok) return state_or_to_do("security", "");
        return now->has_pin ? state_or_to_do("security", "playguard/cadran/pill/pin_set"_i18n)
                            : Says{ "playguard/cadran/pill/pin_none"_i18n, Tone::WARN };
    });
    add("console", "gamepad", ui::tab::console, [now]() { return state_or_to_do("console", ui::hos_text(now->sys.hos_version)); });
    add("preferences", "settings", ui::tab::preferences, []() { return state_or_to_do("preferences", language_spoken()); });

    setup.shortcuts.push_back({ "clock", "globe",
                                [now]() {
                                    return mosaic_home::ShortcutSays{ larger_text() ? "playguard/home/clock"_i18n : tab_name("clock"),
                                                                      now->clock_inaccurate() ? "playguard/cadran/today/to_set"_i18n : "" };
                                },
                                []() { ClockTab::open_screen(); } });
    if (shown("history")) setup.shortcuts.push_back(shortcut("history", "history", ui::tab::history));
    if (shown("boreale")) setup.shortcuts.push_back(shortcut("boreale", "sparkle", ui::tab::boreale));
    if (shown("about")) setup.shortcuts.push_back(shortcut("about", "info", ui::tab::about));
    setup.shortcuts.push_back(mosaic_home::notices_shortcut());
    setup.status = [now]() { return status(*now); };
    auto* home = new mosaic_home::MosaicHome(std::move(setup));
    home->addView(new MessagePlace(*home), 1);   // over the backdrop, before the header
    return home;
}

}   // namespace home_tiles
