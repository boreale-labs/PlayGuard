// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/home_shore.hpp"

#include <algorithm>
#include <optional>
#include <utility>
#include <vector>

#include <aurore/cadran/ui/action_sheet.hpp>
#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/mosaic.hpp>

#include "action/clock_flow.hpp"
#include "action/console_actions.hpp"
#include "action/day_plays_flow.hpp"
#include "action/game_icons.hpp"
#include "action/notices.hpp"
#include "action/pt_flow.hpp"
#include "action/pt_logic.hpp"
#include "action/sidebar_logic.hpp"
#include "activity/cadran_child_activity.hpp"
#include "activity/home_tiles.hpp"
#include "activity/message_place.hpp"
#include "activity/tab_screen_activity.hpp"
#include "app.hpp"
#include "tab/activity_tab.hpp"
#include "tab/clock_tab.hpp"
#include "tab/play_timer_tab.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/date.hpp"
#include "util/klog.hpp"
#include "view/title_state.hpp"

using namespace aurore::literals;

namespace home_shore
{

namespace
{
namespace mosaic = cadran::mosaic;
namespace scene  = horizon_scene;
using cadran::horizon::ShoreLine;
using cadran::horizon::Tone;
using Now = std::shared_ptr<const overview::Reading>;

constexpr int   DAY         = 24 * 60;
constexpr int   MORNING     = 6 * 60;     // where the line begins with no bedtime set
constexpr float BAR         = 84;         // HorizonHome's
constexpr float STATE_TOP   = 84, ACTIONS_TOP = 530, NEXT_TOP = 596;
constexpr float PILL        = 40;         // a small one
constexpr float COVER       = 56;
constexpr float TAB_SIDES   = scene::SIDES - 32;   // its cards, 32 from its edge, under the bar's ends
constexpr float TAB_SCENE   = 0.16f;      // the landscape behind a tab, whose cards must read
constexpr float OFF         = 0.45f;      // an action read-only mode refuses

bool shown(const std::string& tab)
{
    return !sidebar_logic::is_hidden(config::get().hidden_tabs, tab);
}

std::string tab_name(const std::string& tab)
{
    return aurore::getStr("playguard/tabs/" + tab);
}

// A cover on the line, a light ring around it; nullptr for a game without one.
aurore::View* cover(uint64_t app_id)
{
    bool owned = false;
    const int texture = game_icons::texture(app_id, owned);
    if (!texture) return nullptr;
    auto* image = new aurore::Image();
    image->setWidth(aurore::dp(COVER));
    image->setHeight(aurore::dp(COVER));
    image->setCornerRadius(aurore::dp(12));
    image->setScalingType(aurore::ImageScalingType::FIT);
    image->innerSetImage(texture);
    image->setFreeTexture(owned);
    auto* ring = new aurore::Box();
    ring->setCornerRadius(aurore::dp(14));
    ring->setPadding(aurore::dp(2));
    ring->setThemeColor("backgroundColor", "cadran/text");
    ring->addView(image);
    return ring;
}

// Actions side by side. Where a language or the larger text needs more than the
// width, first the icons go, then the row's name.
class Actions : public aurore::Box
{
  public:
    Actions() : aurore::Box(aurore::Axis::ROW)
    {
        this->setAlignItems(aurore::AlignItems::CENTER);
        this->setGap(aurore::dp(GAP));
    }

    // `view` at the end, never narrower than it needs.
    void add(aurore::View* view)
    {
        view->setShrink(0);
        this->addView(view);
    }

    // Empty again.
    void reset()
    {
        this->clearViews();
        this->optional.clear();
        this->asked = false;
        this->alive = std::make_shared<bool>(true);
    }

    // Left out in this order, the first first.
    void may_go(std::vector<aurore::View*> views)
    {
        if (!views.empty()) this->optional.push_back(std::move(views));
    }

    void onLayout() override
    {
        aurore::Box::onLayout();
        if (this->optional.empty() || this->asked || !this->over()) return;
        this->asked = true;
        // Once its texts are measured: the first pass may be too wide
        aurore::sync([this, guard = std::weak_ptr<bool>(this->alive)]() {
            if (guard.expired()) return;
            this->asked = false;
            if (this->optional.empty() || !this->over()) return;
            klog::debug("home", "today: the actions are too wide, one part left out of {}", this->optional.size());
            for (aurore::View* view : this->optional.front()) view->setVisibility(aurore::Visibility::GONE);
            this->optional.erase(this->optional.begin());
        });
    }

  private:
    bool over()
    {
        float wide = -aurore::dp(GAP);
        for (aurore::View* view : this->getChildren())
            if (view->getVisibility() == aurore::Visibility::VISIBLE) wide += view->getWidth() + view->getMarginRight() + aurore::dp(GAP);
        return this->getWidth() > 0 && wide > this->getWidth() + 1;
    }

    static constexpr float GAP = 14;

    std::vector<std::vector<aurore::View*>> optional;
    bool                                    asked = false;
    std::shared_ptr<bool>                   alive = std::make_shared<bool>(true);
};

// The parental controls' state: said quietly in order, a way in when it is not.
class StateRow : public aurore::Box
{
  public:
    explicit StateRow(Now what) : aurore::Box(aurore::Axis::ROW), now(std::move(what))
    {
        this->setJustifyContent(aurore::JustifyContent::FLEX_END);
        this->setAlignItems(aurore::AlignItems::CENTER);
        this->setHeight(aurore::dp(PILL));   // the same line of text either way
    }

    // The focus goes to `after` when what had it is gone.
    void show(aurore::View* after)
    {
        const mosaic_home::Status state = home_tiles::status(*this->now);
        const bool opens = ui::known_paused() || state.tone != Tone::ACCENT;
        if (state == this->said && opens == this->pressable && !this->getChildren().empty()) return;
        klog::debug("home", "parental controls now '{}'", state.text);
        this->said      = state;
        this->pressable = opens;
        const bool had_focus = this->isChildFocused();
        this->clearViews();
        if (!state.text.empty()) {
            auto* words = new mosaic::State(opens ? 18 : 20);   // the pill, clear of the largest figure
            words->set(state.text, state.tone);
            if (opens) {
                aurore::Box* pill = mosaic::shortcut("", "", "", PILL);
                pill->clearViews();
                pill->setId("home/state");
                pill->addView(words);
                pill->registerClickAction([this](aurore::View*) {
                    this->open();
                    return true;
                });
                this->addView(pill);
            } else this->addView(words);
        }
        if (had_focus && after && after->getDefaultFocus()) aurore::Application::giveFocus(after);
    }

    // One to know whatever the place: what is set there is not what applies now.
    bool to_know() const { return ui::known_paused() || this->now->unlocked || app::read_only(); }

  private:
    void open()
    {
        klog::info("home", "the parental controls' state pressed ('{}')", this->said.text);
        if (ui::known_paused()) TitleState::open(TitleState::Kind::PAUSED);
        else if (this->now->unlocked) TitleState::open(TitleState::Kind::UNLOCKED);
        else if (app::read_only()) TitleState::open(TitleState::Kind::READ_ONLY);
        else ui::open_tab(ui::tab::security);
    }

    Now                 now;
    mosaic_home::Status said;
    bool                pressable = false;
};

// Today, laid out again each time the place is shown.
class Today : public std::enable_shared_from_this<Today>
{
  public:
    Today(Now what, std::function<void()> again) : now(std::move(what)), read_again(std::move(again)) {}

    void make(scene::Canvas& canvas);
    void refresh();

    // Set once it is there.
    horizon_home::HorizonHome* home = nullptr;

  private:
    // What the actions depend on: made again when it changes.
    struct Offer
    {
        enum Kind { NONE, EXTRA, RELOCK, SETUP, LIMIT } kind = NONE;
        bool             stop = false, read_only = false;
        std::vector<int> amounts;

        bool operator==(const Offer&) const = default;
    };

    Offer offer() const;
    void  show_headline();
    void  show_day();
    void  show_covers();
    void  show_next();
    void  show_actions();
    void  add_amounts(bool read_only);
    aurore::Box* action(const std::string& id, const std::string& icon, const std::string& text, void (Today::*open)());

    void add_minutes(int minutes);
    void choose_other() { pt_flow::add_extra_time(this->now->pt, this->read_again); }
    void relock() { console_actions::relock("overview", this->read_again); }
    void stop() { pt_flow::stop_today(this->now->pt, this->read_again); }
    void limit() { pt_flow::choose_today_limit(this->now->pt, this->read_again); }
    void set_up() { ui::open_tab(ui::tab::play_timer, "cpt_week"); }
    void child() { aurore::Application::pushActivity(new CadranChildActivity()); }
    void see_clock();

    // The extra time to show the effect of: none before the first game of the day, as
    // the console does not say yet how much is left, nor in read-only mode, which gives none.
    int previewed() const
    {
        const auto ring = pt_logic::ring_state(this->now->pt, ui::today_weekday(), this->now->unlocked);
        return ring.kind == pt_logic::RingState::IDLE || app::read_only() ? 0 : this->preview;
    }

    // Its views are there: this place is the one shown.
    bool here() const { return this->home && this->home->place_shown() == TODAY; }

    Now                   now;
    std::function<void()> read_again;
    Offer                 offered;
    int                   preview = 0;   // the amount of extra time under the focus
    // What the line shows
    struct Drawn
    {
        int                          from, to, now, up;
        bool                         sleeps;
        std::vector<ShoreLine::Part> parts;

        bool operator==(const Drawn& other) const
        {
            return from == other.from && to == other.to && now == other.now && up == other.up && sleeps == other.sleeps &&
                   std::ranges::equal(parts, other.parts, [](const ShoreLine::Part& a, const ShoreLine::Part& b) {
                       return a.from == b.from && a.to == b.to && a.tone == b.tone && a.ahead == b.ahead;
                   });
        }
    };
    std::optional<Drawn>  drawn;
    std::vector<day_plays_flow::Moment> covered;
    int                   covered_from = 0;

    scene::Headline* head    = nullptr;
    ShoreLine*       line    = nullptr;
    Actions*         actions = nullptr;
    aurore::Box*     foot    = nullptr;
    aurore::Label*   next    = nullptr;
    aurore::Box*     clock   = nullptr;
    StateRow*        states  = nullptr;
};

void Today::make(scene::Canvas& canvas)
{
    this->preview = 0;
    this->offered = {};
    this->covered.clear();
    this->drawn.reset();

    // First, for ↑ from the actions to reach it
    this->states = new StateRow(this->now);
    canvas.put(this->states, STATE_TOP);
    this->head = canvas.headline();
    canvas.house();
    this->line = canvas.shore_line();
    this->actions = new Actions();
    canvas.put(this->actions, ACTIONS_TOP);

    this->foot = new aurore::Box(aurore::Axis::ROW);
    this->foot->setAlignItems(aurore::AlignItems::CENTER);
    this->foot->setGap(aurore::dp(20));
    this->foot->setHeight(aurore::dp(PILL));
    this->next = scene::words("", 20);
    this->next->setGrow(1);
    this->next->setWidth(0);
    this->foot->addView(this->next);
    this->clock = mosaic::shortcut("alert", "playguard/notices/clock"_i18n, "", PILL);
    this->clock->setId("home/clock");
    this->clock->setShrink(0);
    for (aurore::View* part : this->clock->getChildren()) {
        if (auto* icon = dynamic_cast<CadranIcon*>(part)) icon->setThemeColor("color", "cadran/amber");
        if (auto* text = dynamic_cast<aurore::Label*>(part)) text->setThemeColor("textColor", "cadran/amber");
    }
    this->clock->setVisibility(aurore::Visibility::GONE);
    this->clock->registerClickAction([this](aurore::View*) {
        this->see_clock();
        return true;
    });
    this->foot->addView(this->clock);
    canvas.put(this->foot, NEXT_TOP);

    this->show_actions();
    this->refresh();
    canvas.setLastFocusedView(this->actions);
}

void Today::refresh()
{
    this->show_headline();
    this->show_day();
    this->show_next();
    this->states->show(this->actions);
    if (this->offer() != this->offered) this->show_actions();
    // The limits the clock is for are on hold while unlocked, which needs the width to be said
    ui::set_visible(this->clock, this->now->clock_inaccurate() && !this->now->unlocked);
    day_plays_flow::read([weak = this->weak_from_this()]() {
        const auto today = weak.lock();
        if (today && today->here()) today->show_day();
    });
}

void Today::show_headline()
{
    using Ring = pt_logic::RingState;
    using Stop = pt_logic::NextStop;
    const overview::Reading& r = *this->now;
    const Ring ring = pt_logic::ring_state(r.pt, ui::today_weekday(), r.unlocked);
    overview::RingWords words = overview::ring_words(r.pt, ring);
    std::string note = overview::played_words(r.pt, r.unlocked, r.log);
    switch (ring.kind) {
        case Ring::COUNTING: {
            words.caption = "playguard/home/left_today"_i18n;
            // The bedtime first: no more play than until then, or none
            const overview::Ahead ahead = overview::ahead(r.pt, r.unlocked);
            if (pt_logic::counts_to_bed(ahead.stop, ahead.left, false)) words = { ui::fmt_played((uint16_t)ahead.stop.in), "playguard/cadran/child/until_bed"_i18n };
            else if (ahead.stop.kind == Stop::BEDTIME_NOW) {
                const PtBedtime& bed = r.pt.bed[ui::today_weekday()];
                words = { date::hh_mm(bed.hour * 60 + bed.minute), "playguard/play_timer/section_bedtime"_i18n };
            }
            break;
        }
        case Ring::ON_HOLD:   // the limit does not count: the words under it say so
        case Ring::FREE:
            if (!r.log.ok) break;
            words = { ui::fmt_played(r.log.played_min), "playguard/home/free_played"_i18n };
            if (ring.kind == Ring::FREE) note.clear();   // the same said twice
            break;
        default: break;
    }
    this->head->set(words.value, words.caption, note);
}

// The day on the shore: what was played, then until when play can go on.
void Today::show_day()
{
    const overview::Reading& r = *this->now;
    const overview::Ahead ahead = overview::ahead(r.pt, r.unlocked);
    const auto& plays = day_plays_flow::today();
    const PtBedtime& bed = r.pt.bed[ui::today_weekday()];
    const int  bed_at = bed.hour * 60 + bed.minute, wake = bed.end_hour * 60 + bed.end_minute;
    // As overview::ahead: nothing stops play while unlocked, or with the timer off
    const bool applies = !r.unlocked && r.pt.fw_supported && r.pt.valid && r.pt.enabled_valid && r.pt.enabled;
    const bool sleeps  = applies && bed.on && bed_at > wake;

    // From the morning, or the hour of what came before it, to bed
    int from = std::min(sleeps ? wake : MORNING, ahead.now / 60 * 60);
    if (!plays.empty()) from = std::min(from, plays.front().from / 60 * 60);
    const int to = sleeps && ahead.now < bed_at ? bed_at : DAY;

    std::vector<ShoreLine::Part> parts;
    const auto add = [&](int a, int b, Tone tone, bool later) {
        a = std::max(a, from);
        b = std::min(b, to);
        if (b > a || (b == a && !later)) parts.push_back({ (float)a, (float)b, tone, later });
    };
    for (const auto& play : plays) add(play.from, std::min(play.to, ahead.now), Tone::ACCENT, false);

    // Not at night, whose limit is the day before's: no play before the morning
    const auto stops = [](const overview::Ahead& a) {
        return a.stop.kind == pt_logic::NextStop::TIME_UP || a.stop.kind == pt_logic::NextStop::BEDTIME;
    };
    int up = ahead.left >= 0 && stops(ahead) ? ahead.now + ahead.left : -1;
    if (up >= 0) add(ahead.now, up, Tone::ACCENT, true);
    if (const int extra = this->previewed(); extra > 0) {
        const overview::Ahead more = overview::ahead(r.pt, r.unlocked, extra);
        if (more.with_extra && stops(more)) {
            const int start = std::max(ahead.now, up);
            up = ahead.now + more.left;
            add(start, up, Tone::WARN, false);
        }
    }

    // The same as before: nothing to draw again
    if (Drawn what{ from, to, ahead.now, up, sleeps, parts }; this->drawn != what) {
        this->drawn = std::move(what);
        this->line->set_range((float)from, (float)to);
        this->line->set_parts(std::move(parts));
        this->line->set_light((float)ahead.now);
        this->line->set_ends(date::hh_mm(from), date::hh_mm(to), to == bed_at && sleeps ? "playguard/cadran/today/tl_bedtime"_i18n : "");
        this->line->set_word((float)up, up > ahead.now && up < to ? date::hh_mm(up) : "");
    }

    if (this->covered != plays || this->covered_from != from) {
        this->covered      = plays;
        this->covered_from = from;
        this->show_covers();
    }
}

// The games played, over their part of the line. Where two would touch, the line keeps the
// last one given: the one played longest.
void Today::show_covers()
{
    this->line->clear_marks();
    if (!game_icons::wanted()) return;
    std::vector<u64> missing;
    std::vector<day_plays_flow::Moment> plays = this->covered;
    std::ranges::stable_sort(plays, {}, [](const auto& play) { return play.to - play.from; });
    for (const auto& play : plays) {
        if (!game_icons::known(play.app_id)) missing.push_back(play.app_id);
        if (aurore::View* picture = cover(play.app_id)) this->line->add_mark((float)(play.from + play.to) / 2, picture);
    }
    klog::debug("home", "today: {} play(s) on the line, {} icon(s) to read", plays.size(), missing.size());
    if (missing.empty()) return;
    game_icons::load(missing, [weak = this->weak_from_this()]() {
        const auto today = weak.lock();
        if (today && today->here()) today->show_covers();
    });
}

void Today::show_next()
{
    ui::set_text(this->next, overview::ahead(this->now->pt, this->now->unlocked, this->previewed()).text);
}

void Today::see_clock()
{
    klog::info("home", "today: clock alert pressed (read-only {})", app::read_only());
    if (this->now->clock_inaccurate() && !app::read_only()) clock_flow::guided(this->read_again);
    else ClockTab::open_screen();
}

Today::Offer Today::offer() const
{
    const overview::Reading& r = *this->now;
    const int today = ui::today_weekday();
    Offer o;
    o.read_only = app::read_only();
    o.stop      = !r.unlocked && pt_logic::can_stop_today(r.pt, today, false);
    if (r.unlocked && !o.read_only) o.kind = Offer::RELOCK;
    else if (pt_logic::can_add_extra_time(r.pt, today, false)) o.kind = Offer::EXTRA;
    else if (r.pt.fw_supported && r.pt.valid && !o.read_only) o.kind = pt_configured(r.pt.block) ? Offer::LIMIT : Offer::SETUP;
    if (o.kind == Offer::EXTRA) o.amounts = config::get().extra_amounts;
    return o;
}

aurore::Box* Today::action(const std::string& id, const std::string& icon, const std::string& text, void (Today::*open)())
{
    return scene::button(id, icon, text, [this, open]() { (this->*open)(); });
}

void Today::add_minutes(int minutes)
{
    if (ui::refuse_read_only()) return;
    pt_flow::add_extra_minutes(this->now->pt, (uint16_t)minutes, this->read_again);
}

void Today::add_amounts(bool read_only)
{
    std::vector<aurore::Box*> amounts;
    for (const int minutes : this->offered.amounts) {
        aurore::Box* amount = scene::button("extra_" + std::to_string(minutes), "", "+" + ui::fmt_limit((uint16_t)minutes),
                                            [this, minutes]() { this->add_minutes(minutes); });
        // Under the focus, the line and the words say when play would end with it
        const auto show_with = [this](int extra) {
            this->preview = extra;
            this->show_day();
            this->show_next();
        };
        amount->getFocusEvent()->subscribe([show_with, minutes](aurore::View*) { show_with(minutes); });
        amount->getFocusLostEvent()->subscribe([show_with](aurore::View*) { show_with(0); });
        amounts.push_back(amount);
    }
    amounts.push_back(this->action("extra_other", "", "…", &Today::choose_other));
    for (aurore::Box* amount : amounts) {
        if (read_only) amount->setAlpha(OFF);
        this->actions->add(amount);
    }
}

void Today::show_actions()
{
    this->offered = this->offer();
    this->preview = 0;
    const bool focused = this->actions->isChildFocused();
    if (!this->actions->getChildren().empty()) klog::debug("home", "today: other actions to offer (kind {})", (int)this->offered.kind);
    this->actions->reset();
    aurore::Label* name = nullptr;
    switch (this->offered.kind) {
        case Offer::EXTRA:
            name = scene::words("playguard/cadran/today/extra"_i18n, 21, "cadran/text", true);
            name->setMarginRight(aurore::dp(6));   // clear of the first amount's light
            this->actions->add(name);
            this->add_amounts(this->offered.read_only);
            break;
        case Offer::RELOCK: this->actions->add(this->action("relock", "lock", "playguard/security/banner_action"_i18n, &Today::relock)); break;
        case Offer::SETUP: this->actions->add(this->action("setup", "timer", "playguard/cadran/today/setup"_i18n, &Today::set_up)); break;
        case Offer::LIMIT: this->actions->add(this->action("limit", "timer", "playguard/cadran/today/limit"_i18n, &Today::limit)); break;
        case Offer::NONE: break;
    }
    this->actions->add(scene::spacer());
    std::vector<aurore::Box*> others;
    if (this->offered.stop) {
        others.push_back(scene::button("stop", "stop", "playguard/cadran/today/stop"_i18n, [this]() {
            if (!ui::refuse_read_only()) this->stop();
        }));
        if (this->offered.read_only) others.back()->setAlpha(OFF);
    }
    others.push_back(this->action("child", "user", "playguard/cadran/today/child"_i18n, &Today::child));
    std::vector<aurore::View*> icons;
    for (aurore::Box* other : others) {
        this->actions->add(other);
        icons.push_back(other->getChildren().front());
    }
    this->actions->may_go(icons);
    if (name) this->actions->may_go({ name });
    if (focused) aurore::Application::giveFocus(this->actions);
}

// A tab as it is over the sidebar, on the landscape kept faint
template <class Tab>
horizon_home::Place tab_place(const std::string& id, const Now& now, const std::function<void(bool)>& on_place)
{
    struct Views
    {
        StateRow* state = nullptr;
        Tab*      tab   = nullptr;
    };
    const auto views = std::make_shared<Views>();
    const auto show_state = [views]() {
        views->state->show(views->tab);
        ui::set_visible(views->state, views->state->to_know());
    };
    return { id, tab_name(id),
             [views, show_state, now, on_place](scene::Canvas& canvas, scene::Scene& behind) {
                 on_place(false);
                 behind.setAlpha(TAB_SCENE);
                 views->state = new StateRow(now);
                 views->state->setMargins(aurore::dp(8), aurore::dp(scene::SIDES), 0, aurore::dp(scene::SIDES));
                 canvas.addView(views->state);
                 views->tab = new Tab();
                 views->tab->start_at_top();
                 views->tab->setGrow(1);
                 views->tab->setMargins(0, aurore::dp(TAB_SIDES), 0, aurore::dp(TAB_SIDES));
                 canvas.addView(views->tab);
                 canvas.setLastFocusedView(views->tab);
                 show_state();
             },
             show_state };   // the tab reads itself again
}
}   // namespace

std::string place_of(int position)
{
    switch (position) {
        case ui::tab::home:
        case ui::tab::dashboard: return TODAY;
        case ui::tab::activity: return shown("activity") ? "activity" : "";
        case ui::tab::play_timer: return shown("play_timer") ? "play_timer" : "";
        default: return "";
    }
}

horizon_home::HorizonHome* make(Now now, Hooks hooks)
{
    const auto today = std::make_shared<Today>(now, std::move(hooks.read_again));
    horizon_home::Setup setup;
    setup.places.push_back({ TODAY, tab_name("dashboard"),
                             [today, read = std::move(hooks.read), on_place = hooks.on_place](scene::Canvas& canvas, scene::Scene& behind) {
                                 if (today->home) {   // back from another place, where it may have been changed
                                     read();
                                     on_place(true);
                                 }
                                 behind.setAlpha(1);
                                 today->make(canvas);
                             },
                             [today]() { today->refresh(); } });
    if (shown("activity")) setup.places.push_back(tab_place<ActivityTab>("activity", now, hooks.on_place));
    if (shown("play_timer")) setup.places.push_back(tab_place<PlayTimerTab>("play_timer", now, hooks.on_place));
    auto* home  = new horizon_home::HorizonHome(std::move(setup));
    today->home = home;
    home->addView(new MessagePlace(*home, scene::SIDES, BAR), 1);   // over the landscape, before the bar
    home->registerAction("playguard/home/all_settings"_i18n, aurore::BUTTON_START, [](aurore::View*) {
        open_all_tabs();
        return true;
    });
    return home;
}

void open_all_tabs()
{
    struct Entry
    {
        const char* id;
        const char* icon;
        int         position;
    };
    static constexpr Entry TABS[] = {
        { "dashboard", "today", ui::tab::dashboard },
        { "activity", "activity", ui::tab::activity },
        { "play_timer", "timer", ui::tab::play_timer },
        { "restrictions", "shield", ui::tab::restrictions },
        { "security", "lock", ui::tab::security },
        { "history", "history", ui::tab::history },
        { "console", "gamepad", ui::tab::console },
        { "boreale", "sparkle", ui::tab::boreale },
        { "preferences", "settings", ui::tab::preferences },
        { "about", "info", ui::tab::about },
    };
    auto* column = new mosaic::Column();
    std::vector<int> positions;
    for (const Entry& tab : TABS) {
        if (!shown(tab.id)) continue;
        const int count = notices::tab_count(tab.id);
        column->add(tab_name(tab.id), count > 0 ? std::to_string(count) : "", mosaic::Column::Lead::ICON, tab.icon);
        positions.push_back(tab.position);
    }
    klog::info("home", "all the tabs: {} in the sheet", positions.size());
    column->on_choose = [positions](int index) {
        const int position = positions[(size_t)index];
        ui::close_sheet([position]() {
            klog::info("home", "all the tabs: {} chosen", position);
            if (position == ui::tab::dashboard) TabScreenActivity::open(position);   // all of Today, not the place
            else ui::open_tab(position);
        });
    };
    mosaic::open_side_sheet("playguard/home/all_settings"_i18n, "", column);
}

}   // namespace home_shore
