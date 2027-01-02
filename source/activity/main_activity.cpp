// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#include "ui/keys.hpp"
#include "activity/main_activity.hpp"

#include <chrono>
#include <cstdlib>
#include <functional>
#include <memory>
#include <vector>

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <aurore/cadran/ui/cadran_modal.hpp>
#include <aurore/cadran/ui/horizon.hpp>
#include <aurore/cadran/ui/mosaic.hpp>

#include "action/sidebar_logic.hpp"
#include "action/clock_check.hpp"
#include "action/companion_flow.hpp"
#include "action/data_notice.hpp"
#include "action/forwarder_flow.hpp"
#include "action/fw_gate.hpp"
#include "action/game_notice.hpp"
#include "action/hbmenu_lock.hpp"
#include "action/lantern_server_flow.hpp"
#include "action/servers_flow.hpp"
#include "action/maintenance_flow.hpp"
#include "action/message_links.hpp"
#include "action/nintendo_dns.hpp"
#include "action/notice_sources.hpp"
#include "action/notices.hpp"
#include "action/play_data.hpp"
#include "action/pt_flow.hpp"
#include "action/time_up_screen.hpp"
#include "action/rescue.hpp"
#include "action/rollback_flow.hpp"
#include "action/schedule_flow.hpp"
#include "action/server_messages_flow.hpp"
#include "action/server_sharing_flow.hpp"
#include "action/session_pause.hpp"
#include "action/start_path.hpp"
#include "action/support_flow.hpp"
#include "action/update_flow.hpp"
#include "action/week_edit.hpp"
#include "activity/forwarders_activity.hpp"
#include "activity/cadran_child_activity.hpp"
#include "activity/home_shore.hpp"
#include "activity/home_tiles.hpp"
#include "activity/loading_activity.hpp"
#include "activity/look_activity.hpp"
#include "activity/moved_activity.hpp"
#include "activity/onboarding_activity.hpp"
#include "activity/tab_screen_activity.hpp"
#include "activity/whats_new_activity.hpp"
#include "app.hpp"
#include "tab/connections_tab.hpp"
#include "tab/tab_base.hpp"
#include "ui/play_ui.hpp"
#include "util/appearance.hpp"
#include "util/config.hpp"
#include "util/look_extra.hpp"
#include "util/look_palette.hpp"
#include "util/perf.hpp"
#include "util/pctl_ops_c.hpp"
#include "view/notice_bell.hpp"
#include "view/title_state.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;

// Nine tabs and two separators do not fit the 720p sidebar at Aurore's
// sizes (70 px items, 30 px separators): the last tabs fell below the edge.
// Tighter items there only; detail cells keep the shared 70 px.
static void compact_sidebar(aurore::View* tab_frame)
{
    auto* sidebar = tab_frame ? dynamic_cast<aurore::Sidebar*>(tab_frame->getView("aurore/tab_frame/sidebar")) : nullptr;
    aurore::SidebarItem* first = sidebar ? sidebar->getItem(0) : nullptr;
    aurore::Box* list = first ? first->getParent() : nullptr;
    if (!list) return;
    list->setPaddingTop(10);
    list->setPaddingBottom(10);
    for (aurore::View* v : list->getChildren()) {
        if (dynamic_cast<aurore::SidebarItem*>(v)) v->setHeight(52);
        else v->setHeight(16);   // a separator: its line is drawn at mid-height
    }
}

namespace
{
MainActivity*            s_live = nullptr;   // the main screen on show, for apply_hidden_tabs()
std::vector<std::string> s_revealed;         // hidden tabs a link opened: shown until the next change of the setting

// The sidebar's tab at `position` (ui::tab), as its id in config::START_TABS; "" for a separator.
std::string tab_id_at(int position)
{
    int n = 0;
    for (const char* t : config::START_TABS) {
        if (ui::tab::of(n++) == position) return t;
    }
    return "";
}

// Shows or hides the sidebar's lines as Preferences › Sidebar says
// (config hidden_tabs, minus the ones a link opened), a separator only while a
// tab follows it. Items keep their positions (ui::tab): nothing is removed.
void apply_hidden(aurore::View* tab_frame)
{
    auto* sidebar = tab_frame ? dynamic_cast<aurore::Sidebar*>(tab_frame->getView("aurore/tab_frame/sidebar")) : nullptr;
    aurore::SidebarItem* first = sidebar ? sidebar->getItem(0) : nullptr;
    aurore::Box* list = first ? first->getParent() : nullptr;
    if (!list) {
        klog::warn("main", "sidebar: no list to hide tabs in");
        return;
    }
    const auto& children = list->getChildren();
    std::vector<sidebar_logic::Entry> entries;
    std::vector<std::string>          ids;
    int position = 0;
    for (aurore::View* v : children) {
        const bool item = dynamic_cast<aurore::SidebarItem*>(v) != nullptr;
        const std::string id = item ? tab_id_at(position) : "";
        const bool hidden = !id.empty() && sidebar_logic::is_hidden(config::get().hidden_tabs, id) && !sidebar_logic::is_hidden(s_revealed, id);
        entries.push_back({ !item, !hidden });
        ids.push_back(id);
        position++;
    }
    const std::vector<bool> shown = sidebar_logic::layout(entries);
    int hidden_count = 0;
    for (size_t i = 0; i < children.size(); i++) {
        const bool was = children[i]->getVisibility() == aurore::Visibility::VISIBLE;
        children[i]->setVisibility(shown[i] ? aurore::Visibility::VISIBLE : aurore::Visibility::GONE);
        if (!shown[i]) hidden_count++;
        if (was != shown[i])
            klog::verbose("main", "sidebar: line {} ({}) {}", i, ids[i].empty() ? "separator" : ids[i], shown[i] ? "shown" : "hidden");
    }
    list->invalidate();
    klog::debug("main", "sidebar: {} of {} lines hidden (config: {}, opened by a link: {})", hidden_count, children.size(),
                config::get().hidden_tabs.size(), s_revealed.size());
}

// A tab a link or the bell opens while it is hidden: shown until the setting
// changes, rather than a link that goes nowhere.
void reveal_if_hidden(aurore::View* tab_frame, int position)
{
    const std::string id = tab_id_at(position);
    if (id.empty() || !sidebar_logic::is_hidden(config::get().hidden_tabs, id) || sidebar_logic::is_hidden(s_revealed, id)) return;
    klog::info("main", "sidebar: '{}' is hidden, shown for this start since something opens it", id);
    s_revealed.push_back(id);
    apply_hidden(tab_frame);
}
}   // namespace

void MainActivity::apply_hidden_tabs()
{
    if (!s_live) {
        klog::debug("main", "sidebar: no main screen to apply the hidden tabs to");
        return;
    }
    s_revealed.clear();
    klog::info("main", "sidebar: {} hidden tab(s)", config::get().hidden_tabs.size());
    if (s_live->has_home()) return;   // no sidebar: every tab has its place there
    apply_hidden(s_live->getView("main_tabs"));
}

// Quits, but first asks to lock again when parental controls are still
// temporarily unlocked (PIN › Unlock temporarily): leaving them so means
// no limit at all until a restart, which is easy to forget on the way out.
// Locking again waits for the screen to be gone, and closes the game PlayGuard
// runs over too (pt_flow::lock_at_exit): back to the HOME menu, locked. Until
// then, the closing screen.
void MainActivity::quit()
{
    if (!pt_flow::lock_at_exit_asked()) {
        aurore::Application::quit();
        return;
    }
    // Drawn before quitting: the last frame, the one the console keeps
    // behind its own screens, is this one rather than PlayGuard's.
    aurore::Application::pushActivity(new LoadingActivity(LoadingActivity::Mode::Closing),
                                    aurore::TransitionAnimation::NONE);
    aurore::sync([]() { aurore::sync([]() { aurore::sync([]() { aurore::Application::quit(); }); }); });
}

// The child screen is shown (the parent hands the console over, or PlayGuard
// starts there) while parental controls are still unlocked temporarily: the
// moment to turn them back on, not the one of quitting. The lock itself waits
// for the end, as at quitting (pt_flow::lock_at_exit).
void MainActivity::offer_relock()
{
    bool unlocked = false;
    if (app::read_only() || session_pause::active() || pt_flow::lock_at_exit_asked() ||
        R_FAILED(pctl_lock_state(nullptr, &unlocked)) || !unlocked)
        return;
    aurore::Logger::info("child screen while unlocked: asking to lock again");
    auto* dialog = ui::dialog("playguard/hints/child_unlocked"_i18n);
    dialog->addButton("playguard/hints/child_lock"_i18n, []() { pt_flow::lock_at_exit(); });
    dialog->addButton("playguard/hints/child_keep"_i18n, []() { pt_flow::keep_unlocked(); });
    cadran::style_dialog(dialog, cadran::Emphasis::DANGER);
    dialog->open();
}

void MainActivity::quit_or_relock()
{
    bool unlocked = false;
    // PlayGuard's own pause locks again by itself as it closes (session_pause::end).
    if (app::read_only() || session_pause::active() || R_FAILED(pctl_lock_state(nullptr, &unlocked)) || !unlocked) {
        aurore::Application::quit();
        return;
    }
    aurore::Logger::info("quitting while unlocked: asking to lock again");
    // Turning them back on first: Aurore focuses a dialog's first button, so
    // a quick A on the way out never leaves the console unlocked.
    auto* dialog = ui::dialog("playguard/hints/exit_unlocked"_i18n);
    dialog->addButton("playguard/hints/exit_lock"_i18n, []() {
        pt_flow::lock_at_exit();
        quit();
    });
    dialog->addButton("playguard/hints/exit_leave"_i18n, []() {
        pt_flow::keep_unlocked();   // chosen: the next start does not lock again
        aurore::Application::quit();
    });
    // The risky choice in coral, as ui::confirm_danger draws it.
    cadran::style_dialog(dialog, cadran::Emphasis::DANGER);
    dialog->open();
}

aurore::View* MainActivity::createContentView()
{
    if (!cadran::mosaic::wanted() && !cadran::horizon::wanted()) return aurore::View::createFromXMLResource("activity/main.xml");
    // Large tiles or the shore, in a box of their own
    this->reading = std::make_shared<overview::Reading>(overview::read());
    auto* root    = new aurore::Box(aurore::Axis::COLUMN);
    root->setAlignItems(aurore::AlignItems::STRETCH);
    root->addView(this->make_home());
    return root;
}

aurore::View* MainActivity::make_home()
{
    if (cadran::horizon::wanted()) {
        home_shore::Hooks hooks;
        hooks.read       = [reading = this->reading]() { *reading = overview::read(); };
        hooks.read_again = ui::guarded(this->alive, []() { refresh_home(); });
        hooks.on_place   = [this](bool today) {   // B quits from Today, goes back to it from elsewhere
            this->getContentView()->updateActionHint(aurore::BUTTON_B, aurore::getStr(today ? "hints/exit" : "hints/back"));
            aurore::Application::getGlobalHintsUpdateEvent()->fire();
        };
        this->shore = home_shore::make(this->reading, std::move(hooks));
        return this->shore;
    }
    this->tiles = home_tiles::make(this->reading);
    return this->tiles;
}

void MainActivity::start_home()
{
    aurore::View* content = this->getContentView();
    content->registerAction("playguard/hints/refresh"_i18n, keys::REFRESH, [this](aurore::View*) {
        this->read_home();
        return true;
    });
    this->play_listener = play_data::listen([]() { refresh_home(); });
    // As often as Today
    this->home_timer.setPeriod(5000);
    this->home_timer.setCallback([]() {
        if (app::in_focus()) refresh_home();
    });
    this->home_timer.start();
}

void MainActivity::read_home()
{
    perf::Timed timed("Home refresh");
    ui::SameTime same;
    *this->reading = overview::read();
    if (this->tiles) this->tiles->refresh();
    else this->shore->refresh();
}

bool MainActivity::home_on_top()
{
    return s_live && s_live->has_home() && ui::on_top(s_live) && (!s_live->shore || s_live->shore->place_shown() == home_shore::TODAY);
}

void MainActivity::refresh_home()
{
    if (s_live && s_live->has_home() && ui::on_top(s_live)) s_live->read_home();
}

namespace
{
bool s_child_start = false;   // Preferences › Start on the child screen, for this start
}

void MainActivity::start_on_child()
{
    s_child_start = true;
}

void MainActivity::open_child_if_asked()
{
    if (!s_child_start) return;
    s_child_start = false;
    aurore::Application::pushActivity(new CadranChildActivity(), aurore::TransitionAnimation::NONE);
}

void MainActivity::onContentAvailable()
{
    klog::debug("main", "MainActivity: opened");
    // For the desktop smoke test: the start screens (lock, rescue) lead here.
    aurore::Logger::info("main screen opened");
    s_live = this;
    s_revealed.clear();
    if (this->has_home()) {
        this->start_home();
    } else {
        this->update_title();
        compact_sidebar(this->getView("main_tabs"));
        apply_hidden(this->getView("main_tabs"));
        // The frame after the design boards.
        cadran::style_frame(dynamic_cast<aurore::AppletFrame*>(this->getContentView()), this->getView("main_tabs"));
    }
    this->first_reads = first_read::watch(this);

    // B on the sidebar quits (the tabs themselves send B back to the sidebar),
    // but only when pressed twice within 2 s: one stray B never closes the app.
    this->getContentView()->registerAction("hints/exit"_i18n, aurore::BUTTON_B, [this](aurore::View*) {
        // From another place of the shore, back to Today first
        if (this->shore && this->shore->place_shown() != home_shore::TODAY) return this->shore->show_place(home_shore::TODAY);
        static aurore::Time last_press = 0;
        const aurore::Time now = aurore::getCPUTimeUsec();
        if (last_press && now - last_press < 2000000) {
            last_press = 0;
            // The week's changes not saved yet, wherever they were made: asked first.
            console_week().ask_before_leaving([]() { quit_or_relock(); });
            return true;
        }
        last_press = now;
        ui::notify("playguard/hints/exit_again"_i18n);
        return true;
    });

    // Y: the notification bell's list, from any tab, its count in the footer,
    // and each tab's entries to do on a badge (boreale-kit's NoticeBell). A tab
    // with its own Ⓨ shows that one instead (the focused view's wins).
    // With − below, the footer's optional keys: left out of it, − first, when
    // a screen's own keys need their room (Aurore, patch 0020).
    aurore::setHintsOptionalOwner(this->getContentView());
    this->notice_listener = NoticeBell::attach(this->getContentView());
    // −: Preferences, in the footer.
    const auto preferences = [](aurore::View*) {
        klog::info("ui", "-: opening Preferences");
        ui::open_tab(ui::tab::preferences);
        return true;
    };
    this->getContentView()->registerAction("playguard/tabs/preferences"_i18n, keys::PREFERENCES, preferences);
#if !defined(__SWITCH__) && !defined(__EMSCRIPTEN__)
    this->getContentView()->registerAction(aurore::AuroreKeyCombination(aurore::AURORE_KBD_KEY_MINUS), preferences);
#endif

    // Preferences › Start on: that tab rather than Today (first, so the
    // questions below keep the focus they take); the one another Boréale
    // homebrew's bell opened PlayGuard at, if any.
    // A tab hidden in the sidebar never starts the app, unless another homebrew's bell
    // asked for it; the tiles and the shore, which have no sidebar, hide none.
    const std::vector<std::string> hidden = this->has_home() ? std::vector<std::string>{} : config::get().hidden_tabs;
    const std::string start_tab = app::open_route().empty() ? sidebar_logic::start_tab(SIDEBAR, config::get().start_tab, hidden)
                                                            : app::open_route();
    int start = 0;
    for (const char* t : config::START_TABS) {
        if (start_tab == t) break;
        start++;
    }
    if (start > 0 && start < (int)(sizeof(config::START_TABS) / sizeof(config::START_TABS[0]))) {   // ui::tab::of knows them all
        aurore::sync([this, start]() {
            if (this->has_home()) {
                if (ui::on_top(this)) this->open_tab(ui::tab::of(start));
                return;
            }
            auto* frame = dynamic_cast<aurore::TabFrame*>(this->getView("main_tabs"));
            if (frame && ui::on_top(this)) {
                reveal_if_hidden(frame, ui::tab::of(start));
                frame->focusTab(ui::tab::of(start));
            }
        });
    }

    // Stopped in the middle of a change last time: lock again first. Then, for
    // a limit changed for an earlier day, put the usual one back (extra time:
    // by itself; no more play today: asked, or as the preference says).
    aurore::sync([]() {
        pt_flow::relock_if_interrupted();
        pt_flow::offer_extra_time_restore();
        pt_flow::keep_end_signalled();
        schedule_flow::check(true);   // a profile scheduled for a period: its start or its end
    });
    // Background checks and what the bell shows, after the first frame: the
    // screen is drawn first, then one step per frame, in this order (the
    // firmware screen, the first steps, "What's new" and the reminders each
    // claim the one start screen in turn: ui::claim_start_screen). Several
    // read the SD card or the HOME menu (a second or more on a console), which
    // the PIN's start waited for before the screen showed.
    if (s_child_start) this->steps_waiting = true;
    else this->start_steps();

    this->notice_timer.setPeriod(60000);
    this->notice_timer.setCallback([this]() {
        if (!app::in_focus() || !ui::on_top(this)) return;
        notice_sources::sweep_if_stale();
        maintenance_flow::tick();
        server_messages_flow::tick();
        server_sharing_flow::tick();
        companion_flow::tick();
    });
    this->notice_timer.start();

    this->day = ui::today_date();
    this->day_timer.setPeriod(30000);
    this->day_timer.setCallback([this]() {
        // Only on the main screen, not behind a dialog: the date is compared
        // again at the next tick otherwise.
        if (!app::in_focus() || !ui::on_top(this)) return;
        const std::string today = ui::today_date();
        pt_flow::keep_end_signalled();   // the companion app may have changed what happens when the time is up
        schedule_flow::check(false);   // asked once a day, when nothing else was in front
        time_up_screen::restore();     // only when a bedtime could not be set again
        if (today == this->day) {
            pt_flow::retry_extra_time_restore();   // only after a state that could not be read
            return;
        }
        this->day = today;
        pt_flow::offer_extra_time_restore();
    });
    this->day_timer.start();
}

namespace
{
// The picture of the main screen in a look, for its card (tools/look_previews.py makes them).
std::string look_picture(const std::string& look, const std::string& palette, bool dark)
{
    const bool plain = look == appearance::BOREALE && palette != look_palette::LANDSCAPE;
    return "img/looks/" + look + (plain ? "_plain" : "") + (dark ? "_dark" : "_light") + ".jpg";
}

// Whether the looks are still to be offered: a new install, or settings from
// before there were several. Not when the answer could not be kept.
bool look_to_choose()
{
    if (config::loaded() == config::Loaded::Stuck || config::shared_newer()) return false;
    return look_extra::ask(config::get().look) != look_extra::Ask::NO;
}

// A new install: the look, then the first steps. An update from a version with
// one look: what's new, the look, where the settings went, and the first steps while
// nothing is set up. Without those screens, "What's new" comes later (support_flow::at_start).
void open_start_path()
{
    const bool look = look_to_choose(), moved = MovedActivity::wanted_at_start(), steps = OnboardingActivity::wanted_at_start();
    if (!look && !moved && !steps) return;
    if (!ui::claim_start_screen("the first screens")) return;
    std::vector<start_path::Step> path;
    if ((look || moved) && support_flow::take_whats_new())
        path.push_back({ "what's new", "kit/notices/whats_new", []() { return new WhatsNewActivity(); } });
    if (look) path.push_back({ "look", "kit/prefs/appearance", []() { return new LookActivity(look_picture); } });
    if (moved) path.push_back({ "moved", "playguard/home/all_settings", []() { return new MovedActivity(); } });
    if (steps) path.push_back({ "first steps", "playguard/onboarding/title", []() { return new OnboardingActivity(); } });
    aurore::sync([path]() { start_path::run(path); });
}
}   // namespace

// The steps run one frame after the other, the first two frames after the
// screen is built: drawn first. A step is timed for the diagnostic report.
void MainActivity::start_steps()
{
    struct Step
    {
        const char* name;
        std::function<void()> run;
        // A step that waits for a task of its own: runs, then calls `finish`
        // on the main thread (run is empty then).
        std::function<void(std::function<void()>)> run_async = nullptr;
    };
    auto steps = std::make_shared<std::vector<Step>>();
    steps->push_back({ "Start-up: checks", [this]() {
        // A newer version (daily when opted in, and while one is known and not
        // installed: its screen), a network clock off (opt-in), the installed
        // games (off the main thread: the bell says which cannot start).
        update_flow::at_start(this);
        clock_check::at_start();
        game_notice::at_start();
    } });
    steps->push_back({ "Start-up: first screens", []() {
        // Firmware newer than the verified one: the firmware screen (or the
        // remembered choice). Else what a new install or an update has to
        // show, one screen after the other.
        fw_gate::on_main_screen();
        open_start_path();
    } });
    // Settings, history or a recovery report found damaged, a build gone back
    // from, a crash since the last start, the recovery module waiting for a restart, what
    // the other homebrews have to do: in the notification bell. The files are
    // read on a task of their own (a tenth of a second or more on a cold SD
    // card), the notices set after, on the main thread.
    steps->push_back({ "Start-up: data notices", nullptr, [](std::function<void()> finish) {
        const std::string crash_seen = config::get().crash_seen;
        ui::in_background("data notices", [finish, crash_seen]() {
            const auto start = std::chrono::steady_clock::now();
            struct Read
            {
                data_notice::Scan data;
                notice_sources::StartScan bell;
                bool rescue_restart = false;
            };
            auto read = std::make_shared<Read>();
            read->data   = data_notice::scan();
            read->bell   = notice_sources::scan_start(crash_seen);
            read->rescue_restart = !app::switch2() && rescue::scan_restart();
            aurore::Logger::debug("start-up: data notices read in {:.1f} ms",
                                  std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count());
            if (ui::quitting()) return;
            aurore::sync([finish, read]() {
                {
                    perf::Timed timed("Start-up: data notices shown");
                    data_notice::at_start(read->data);
                    rollback_flow::note_went_back();
                    notice_sources::note_crash(read->bell);
                    notices::publish();
                    rescue::at_start(read->rescue_restart);
                }
                finish();
            });
        });
    } });
    // The HOME menu is read on a task of its own (a second or more with many
    // games), then the homebrew menu's lock and the forwarders made here (the
    // bell) are worked out on the main thread from that reading.
    steps->push_back({ "Start-up: HOME menu read", nullptr, [](std::function<void()> finish) {
        forwarder_flow::prefetch_home_menu(std::move(finish));
    } });
    steps->push_back({ "Start-up: homebrew menu", []() {
        if (!app::switch2())   // Atmosphère's homebrew menu, its lock and forwarders
            hbmenu_lock::at_start([]() { aurore::Application::pushActivity(new ForwardersActivity()); });
        forwarder_flow::release_home_menu();
    } });
    // Connections' list of homebrews, read now on a task of its own: its
    // first refresh only copies it.
    steps->push_back({ "Start-up: homebrews list", nullptr, [](std::function<void()> finish) {
        ConnectionsTab::prefetch_apps(std::move(finish));
    } });
    steps->push_back({ "Start-up: DNS.mitm", []() {
        if (!app::switch2()) nintendo_dns::at_start();
    } });
    steps->push_back({ "Start-up: reminders", [this]() {
        // Then, with nothing else in front: "What's new" after an update, else
        // the monthly "Support PlayGuard" reminder. The agent sysmodule on the
        // SD card is not the one this PlayGuard carries: the offer to update it.
        support_flow::at_start(this);
    } });
    // What the bell shows, read now and every minute after that: Today reads
    // the same every 5 s while it is shown.
    steps->push_back({ "Start-up: bell", []() { notice_sources::sweep(); } });
    // Before what asks the server for anything: a maintenance it is in is said once, calmly.
    steps->push_back({ "Start-up: server maintenance", []() { lantern_server_flow::watch_maintenance([](const lantern_kit::Server& server) { servers_flow::open_server(server.id); }); } });
    // What the server asks of this console, in its turn as "What's new".
    steps->push_back({ "Start-up: server sharing", [this]() { server_sharing_flow::start(this); } });
    // The other servers that the person who runs one names: asked on the bell.
    steps->push_back({ "Start-up: companion servers", []() {
        companion_flow::start({ .changed = []() {
            klog::info("server", "Lantern servers: the list changed");
            lantern_server_flow::forget_if_changed();
            ui::refresh_shown_tab();
        } });
    } });
    // Last, so that a message comes over no screen of the ones above.
    steps->push_back({ "Start-up: server messages", []() { message_links::start(); } });

    auto next = std::make_shared<std::function<void(size_t)>>();
    const auto begun = std::chrono::steady_clock::now();
    const auto ms_since = [](std::chrono::steady_clock::time_point t) {
        return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t).count();
    };
    *next = [this, steps, next, begun, ms_since, alive = std::weak_ptr<bool>(this->alive)](size_t i) {
        if (alive.expired()) return;
        if (i >= steps->size()) {
            aurore::Logger::info("start-up steps over after {:.0f} ms", ms_since(begun));
            return;
        }
        const Step& step = (*steps)[i];
        if (step.run_async) {
            // Timed from here to the end of the task, on the main thread.
            const auto start = std::chrono::steady_clock::now();
            const char* name = step.name;
            step.run_async([next, i, start, name, ms_since]() {
                const double ms = ms_since(start);
                perf::record(name, ms);
                aurore::Logger::debug("{}: {:.1f} ms, the screen drawn meanwhile", name, ms);
                aurore::sync([next, i]() { (*next)(i + 1); });
            });
            return;
        }
        const auto start = std::chrono::steady_clock::now();
        {
            perf::Timed timed(step.name);
            step.run();
        }
        aurore::Logger::debug("{}: {:.1f} ms on the main thread", step.name, ms_since(start));
        aurore::sync([next, i]() { (*next)(i + 1); });
    };
    // Two frames first: the first one draws the screen.
    aurore::sync([next]() { aurore::sync([next]() { (*next)(0); }); });
}

MainActivity::~MainActivity()
{
    notices::unlisten(this->notice_listener);
    if (this->play_listener) play_data::unlisten(this->play_listener);
    if (s_live == this) s_live = nullptr;
    if (aurore::getHintsOptionalOwner() == this->getContentView()) aurore::setHintsOptionalOwner(nullptr);
}

void MainActivity::open_tab(int position, const std::string& row)
{
    if (this->has_home()) {
        aurore::sync([this, guard = std::weak_ptr<bool>(this->alive), position, row]() {
            if (guard.expired()) return;
            // The whole tab on its own screen when one of its lines is asked for
            const std::string place = this->shore && ui::on_top(this) ? home_shore::place_of(position, row) : "";
            if (!place.empty()) this->open_place(place, row);
            else if (position != ui::tab::home) TabScreenActivity::open(position, row);
        });
        return;
    }
    auto* frame = dynamic_cast<aurore::TabFrame*>(this->getView("main_tabs"));
    if (!frame) return;
    if (position == ui::tab::home) position = ui::tab::dashboard;   // the tiles, then the sidebar chosen
    aurore::sync([frame, position, row]() {
        reveal_if_hidden(frame, position);
        frame->focusTab(position);   // replaces the tab content
        const auto& children = frame->getChildren();
        if (children.size() < 2) return;
        aurore::View* focus = children.back();
        if (aurore::View* cell = row.empty() ? nullptr : focus->getView(row))
            if (cell->getVisibility() == aurore::Visibility::VISIBLE) focus = cell;
        aurore::Application::giveFocus(focus);
    });
}

void MainActivity::open_place(const std::string& place, const std::string& row)
{
    klog::debug("main", "shore: place '{}' opened, on '{}'", place, row);
    this->shore->show_place(place);
    aurore::View* line = row.empty() ? nullptr : this->shore->getView(row);
    if (line && line->getVisibility() == aurore::Visibility::VISIBLE) aurore::Application::giveFocus(line);
}

void MainActivity::update_title()
{
    // The app's name alone: the rail names the open tab, and the version and the
    // header's pill (below) need the room. What the user must know whatever the
    // tab (temporarily unlocked: the play timer is not counting; read-only) is
    // the pill, which a tap undoes (view/title_state).
    if (this->has_home()) {
        refresh_home();   // their header says it
        return;
    }
    auto* frame = dynamic_cast<aurore::AppletFrame*>(this->getContentView());
    if (!frame) return;
    frame->setTitle("playguard/title"_i18n);
    // The header's pill says when parental controls are unlocked or the app
    // read-only, on every screen.
    cadran::refresh_pill();
}

// Back from a dialog or a screen: a tab may have hidden the view that opened
// it meanwhile (Today's refresh, every 5 s and on new play data).
void MainActivity::onResume()
{
    klog::verbose("main", "MainActivity: resumed");
    ui::keep_focus(this);
    if (this->has_home()) {
        aurore::setHintsOptionalOwner(this->getContentView());   // a tab's own screen took it
        // Once the focus is back here
        aurore::sync([alive = std::weak_ptr<bool>(this->alive), this]() {
            if (alive.expired()) return;
            refresh_home();
        });
    }
    // The parent came in from the child screen: the start-up checks, now.
    if (this->steps_waiting && ui::on_top(this)) {
        this->steps_waiting = false;
        this->start_steps();
    }
    // Once the focus is back here, and what came over it gone.
    aurore::sync([alive = std::weak_ptr<bool>(this->alive)]() {
        if (alive.expired()) return;
        maintenance_flow::tick();
        server_messages_flow::tick();
        server_sharing_flow::tick();
    });
}
