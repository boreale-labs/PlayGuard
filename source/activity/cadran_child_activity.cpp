// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/cadran_child_activity.hpp"

#include <format>
#include <string>
#include <utility>

#include <aurore/cadran/ui/cadran_frame.hpp>
#include <aurore/cadran/ui/cadran_kit.hpp>
#include <aurore/cadran/ui/horizon.hpp>
#include <aurore/cadran/ui/motion.hpp>

#include "action/child_words.hpp"
#include "action/console_lock.hpp"
#include "action/frame_stats_flow.hpp"
#include "action/pin_lock.hpp"
#include "action/pt_flow.hpp"
#include "action/pt_logic.hpp"
#include "action/sync_flow.hpp"
#include "activity/main_activity.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/date.hpp"
#include "util/klog.hpp"
#include "view/child_shore.hpp"

using namespace aurore::literals;

namespace
{
// Why the child cannot ask, in the child's words.
std::string block_words(SyncAskBlock block)
{
    switch (block) {
        case SyncAskBlock_Disabled: return "playguard/cadran/child/ask_off"_i18n;
        case SyncAskBlock_Newer: return "playguard/cadran/child/ask_newer"_i18n;
        case SyncAskBlock_LinkOff: return "playguard/cadran/child/ask_offline"_i18n;
        case SyncAskBlock_PolicyOff:
        case SyncAskBlock_TimerWrites: return "playguard/cadran/child/ask_refused"_i18n;
        case SyncAskBlock_ReadOnly: return "playguard/cadran/child/ask_read_only"_i18n;
        case SyncAskBlock_NoLimit: return "playguard/cadran/child/no_extra"_i18n;
        case SyncAskBlock_Pending: return "playguard/cadran/child/ask_pending"_i18n;
        case SyncAskBlock_Cooldown: return "playguard/cadran/child/ask_cooldown"_i18n;
        case SyncAskBlock_Clock: return "playguard/cadran/child/ask_clock"_i18n;
        case SyncAskBlock_Invalid:
        case SyncAskBlock_None: break;
    }
    return "playguard/cadran/child/ask_offline"_i18n;
}

void keep_size(aurore::View* view)
{
    if (auto* label = dynamic_cast<aurore::Label*>(view)) label->setFontScaled(false);
    if (auto* box = dynamic_cast<aurore::Box*>(view))
        for (aurore::View* child : box->getChildren()) keep_size(child);
}
}   // namespace

aurore::View* CadranChildActivity::createContentView()
{
    if (!cadran::horizon::wanted()) return aurore::View::createFromXMLResource("activity/cadran_child.xml");
    this->shore = new ChildShore();
    return this->shore;
}

// The frame, its keys and the ring.
void CadranChildActivity::dress_ring()
{
    auto* frame = dynamic_cast<aurore::AppletFrame*>(this->getContentView());
    if (frame) frame->addView(cadran::make_glow(640.0f, 330.0f, 330.0f, "cadran/glow_strong"), 0);
    // The mark and the title; at the right, the parent's keys, small (the
    // footer keeps the child's own, alone).
    cadran::style_header(frame, nullptr, "", false, false);
    if (aurore::Box* header = frame ? frame->getHeader() : nullptr) {
        auto* keys = new aurore::Box(aurore::Axis::ROW);
        keys->setAlignItems(aurore::AlignItems::CENTER);
        keys->setMarginRight(16);
        for (const auto& [letter, text] : { std::pair<const char*, std::string>{ "A", "playguard/cadran/child/back"_i18n },
                                            { "Y", "playguard/cadran/child/extra"_i18n } }) {
            aurore::Box* bubble = cadran::kit::key(letter);
            bubble->setMarginLeft(18);
            bubble->setMarginRight(8);
            keys->addView(bubble);
            auto* label = new aurore::Label();
            label->setText(text);
            label->setFontSize(15);
            label->setFontScaled(false);
            label->setSingleLine(true);
            label->setThemeColor("textColor", "cadran/text2");
            keys->addView(label);
        }
        header->addView(keys, 1);
    }

    ring->setShowLeft(true);
    ring->setTip(true);     // where the time is, a point of light at the arc's end
    ring->setRolls(true);   // the minutes roll as they go
    ring->setValueSize(96);
    ring->setCaptionSize(22);
    // Already sized for the room: the larger text leaves it as it is.
    if (aurore::View* root = this->getView("child_root")) keep_size(root);

    // The screen itself takes the focus (highlight hidden): otherwise the
    // previous screen's focused button keeps its ring, drawn over this one.
    if (aurore::View* root = this->getView("child_root")) {
        root->setHideHighlight(true);
        aurore::Application::giveFocus(root);
        motion::reveal(root, 10.0f, 220);   // the ring and its chips rise into place
    }
}

void CadranChildActivity::onContentAvailable()
{
    klog::debug("cadran_child", "CadranChildActivity: opened");
    frame_stats_flow::set_screen("activity/cadran_child");
    if (this->shore) aurore::Application::giveFocus(this->shore);
    else this->dress_ring();
    // Back to the parent's screens only with the PIN (none on the console: at once).
    this->getContentView()->registerAction("playguard/cadran/child/back"_i18n, aurore::BUTTON_A, [](aurore::View*) {
        if (!pin_lock::ask(pin_lock::Reason::Open)) {
            ui::refuse(pin_lock::refusal_text());
            return true;
        }
        aurore::Application::popActivity();
        return true;
    }, !this->shore);   // the ring's header says it, with Ⓨ
    this->getContentView()->registerAction("playguard/cadran/child/play"_i18n, aurore::BUTTON_B, [](aurore::View*) {
        MainActivity::quit();   // the lock was offered as this screen opened
        return true;
    });
    // Extra time from here, the parent by the child: the PIN, then the
    // amounts, and the child screen stays.
    const auto extra = [this](aurore::View*) {
        if (ui::refuse_read_only()) return true;
        PtState pt;
        pctl_play_timer_query(&pt);
        const int wd = ui::today_weekday();
        if (!pt.fw_supported || !pt.valid || pt.day_min[wd] == PT_DAY_NOLIMIT || ui::known_unlocked()) {
            ui::notify("playguard/cadran/child/no_extra"_i18n);
            return true;
        }
        if (!pin_lock::ask()) {
            ui::refuse(pin_lock::refusal_text());
            return true;
        }
        pt_flow::add_extra_time(pt, ui::guarded(this->alive, [this]() { this->refresh(); }));
        return true;
    };
    this->getContentView()->registerAction("playguard/cadran/child/extra"_i18n, aurore::BUTTON_Y, extra, !this->shore);
    // The child's own: asks a parent who is away, grants nothing, no PIN.
    this->getContentView()->registerAction("playguard/cadran/child/ask"_i18n, aurore::BUTTON_X, [this](aurore::View*) {
        this->ask_for_time();
        return true;
    });

    // Parental controls still unlocked temporarily: offered to turn them back
    // on now (after the first frame), not as the child leaves.
    aurore::sync([]() { MainActivity::offer_relock(); });
    this->refresh();
    this->timer.setPeriod(5000);
    this->timer.setCallback([this]() { this->refresh(); });
    this->timer.start();
}

void CadranChildActivity::ask_for_time()
{
    PtState pt;
    pctl_play_timer_query(&pt);
    const bool limited = pt.fw_supported && pt.valid && pt.day_min[ui::today_weekday()] != PT_DAY_NOLIMIT &&
                         !ui::known_unlocked() && !console_lock::active();
    const sync_flow::TimeRequest request = sync_flow::time_request();
    SyncAskBlock block = request.block;
    if (block == SyncAskBlock_None && !limited) block = SyncAskBlock_NoLimit;
    if (request.enabled && request.agent_old) {
        klog::warn("ask", "no time request: the agent is from before them");
        ui::info("playguard/cadran/child/ask_update"_i18n);
        return;
    }
    if (block != SyncAskBlock_None) {
        klog::info("ask", "no time request: {}", sync_ask_block_name(block));
        ui::info(block_words(block));
        return;
    }
    // The amounts of "Extra time", those a request may carry.
    std::vector<int> amounts;
    std::vector<std::string> labels;
    for (int minutes : config::get().extra_amounts)
        if (minutes >= SYNC_ASK_MIN_MINUTES && minutes <= SYNC_ASK_MAX_MINUTES) {
            amounts.push_back(minutes);
            labels.push_back("+" + ui::fmt_limit((uint16_t)minutes));
        }
    if (amounts.empty()) return;
    ui::pick("playguard/cadran/child/ask"_i18n, labels, 0, ui::guarded(this->alive, [this, amounts](int index) {
        sync_flow::ask_time((uint16_t)amounts[(size_t)index], true);
        // Published at the link's next turn: said as soon as it is.
        for (const int ms : { 600, 1800 }) aurore::delay(ms, ui::guarded(this->alive, [this]() { this->refresh(); }));
    }), false);
}

std::string CadranChildActivity::request_words()
{
    const sync_flow::TimeRequest request = sync_flow::time_request();
    // An answer is said on the day it was asked, not after.
    if (!request.enabled || request.status == SyncAsk_None || !ui::time_text(request.ts).starts_with(ui::today_date())) return "";
    switch (request.status) {
        case SyncAsk_Pending: return aurore::getStr("playguard/cadran/child/asked", "+" + ui::fmt_limit(request.minutes));
        case SyncAsk_Granted: return aurore::getStr("playguard/cadran/child/granted", "+" + ui::fmt_limit(request.granted));
        case SyncAsk_Declined: return "playguard/cadran/child/declined"_i18n;
        case SyncAsk_Expired: return "playguard/cadran/child/expired"_i18n;
        default: return "";
    }
}

void CadranChildActivity::refresh()
{
    klog::verbose("cadran_child", "CadranChildActivity: refresh");
    PtState pt;
    pctl_play_timer_query(&pt);
    const child_words::Says says = child_words::read(pt);
    const std::string request = this->request_words();
    if (this->shore) {
        this->shore->show(says, pt, request);
        return;
    }
    ring->setFraction(says.ring.fraction);
    ring->setValue(says.left);
    ring->setCaption(says.caption);
    if (says.ending) ui::set_text(end_text, aurore::getStr("playguard/cadran/child/end", date::hh_mm(says.next.at)));
    end_icon->setThemeColor("color", says.last ? "cadran/amber" : "cadran/teal");
    end_text->setThemeColor("textColor", says.last ? "cadran/amber" : "cadran/text");
    ui::set_visible(end_chip.getView(), says.ending);
    // The beat of the last minutes, faster in the last one.
    ring->setPulse(says.last, says.last && says.next.in <= 1);
    // The time just up (seen counting before): the arc has emptied, the end
    // chip breathes once, then all is still.
    const bool up = says.ring.kind == pt_logic::RingState::TIME_UP;
    if (up && this->was_counting && says.ending) motion::breathe(end_chip.getView(), 0.45f, 900);
    this->was_counting = says.ring.kind == pt_logic::RingState::COUNTING;
    ui::set_visible(bed_chip.getView(), !says.bed.empty());
    if (!says.bed.empty()) {
        bedtime->setText(says.bed);
        bed_icon->setThemeColor("color", says.bed_soon ? "cadran/amber" : "cadran/text2");
        bedtime->setThemeColor("textColor", says.bed_soon ? "cadran/amber" : "cadran/text");
    }
    // What the console does then (When the time is up).
    // The child's request, when there is one, takes its place.
    time_up->setText(!request.empty() ? request
                     : pt.valid && pt.alarm_only ? "playguard/cadran/child/warns"_i18n : "playguard/cadran/child/stops"_i18n);
}
