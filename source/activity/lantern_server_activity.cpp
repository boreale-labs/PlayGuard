// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "activity/lantern_server_activity.hpp"

#include <optional>
#include <utility>

#include <aurore/cadran/ui/cadran_list.hpp>

#include "action/lantern_server_flow.hpp"
#include "action/message_links.hpp"
#include "action/notices.hpp"
#include "action/pin_lock.hpp"
#include "action/server_backup_flow.hpp"
#include "action/server_sharing_flow.hpp"
#include "kit_text.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"
#include "view/server_card.hpp"

using namespace aurore::literals;
using lantern_server_flow::Answer;
using settings_lines::Line;
using settings_lines::Lines;

namespace
{
bool connected() { return lantern_server_flow::current().has_value(); }

bool signed_out()
{
    const auto mine = lantern_server_flow::current();
    return mine && (mine->uid.empty() || lantern_server_flow::seen().answer == Answer::SIGNED_OUT);
}

bool away() { return connected() && !signed_out() && lantern_server_flow::seen().answer == Answer::AWAY; }
bool held() { return connected() && !signed_out() && lantern_server_flow::seen().held && !away(); }
bool terms_due() { return held() || away(); }

bool has_messages() { return connected() && !signed_out() && !terms_due() && message_links::shown(); }
bool has_backups() { return connected() && !terms_due() && server_backup_flow::shown(); }
bool has_sharing() { return connected() && !signed_out() && lantern_server_flow::seen().sharing != sharing::Offer::NONE; }

std::string server_name()
{
    const auto mine = lantern_server_flow::current();
    if (!mine) return "playguard/server/not_connected"_i18n;
    return signed_out() ? "playguard/server/signed_out"_i18n : lantern_server_flow::name_of(*mine);
}

bool in_maintenance() { return connected() && !signed_out() && lantern_server_flow::in_maintenance(); }

// What stands in the way, or why connect one; "" once it offers something.
std::string note()
{
    if (!connected()) return "playguard/server/connect_why"_i18n;
    if (signed_out()) return "playguard/server/note_signed_out"_i18n;
    // Under way or planned: said over what the server offers, which stays.
    if (const std::string said = lantern_server_flow::maintenance_note(); !said.empty()) return said;
    // Not a breakdown: what it requires, and what this app does without it.
    if (const auto mine = lantern_server_flow::current(); mine && terms_due())
        return kit_text::str(away() ? "terms/away" : "terms/line_held", lantern_server_flow::name_of(*mine));
    const Answer answer = lantern_server_flow::seen().answer;
    if (answer == Answer::SILENT) return "playguard/server/note_silent"_i18n;
    if (has_messages() || has_backups() || has_sharing()) return "";
    return answer == Answer::READ ? "playguard/server/note_nothing"_i18n : "playguard/server/note_asking"_i18n;
}
}   // namespace

std::string LanternServerActivity::summary(bool& todo)
{
    todo = signed_out() || held() || notices::count_of({ "server_backup" }) > 0;
    if (in_maintenance()) return kit_text::str("maintenance/now");
    if (held()) return "playguard/server/held"_i18n;
    if (away()) return "playguard/server/away"_i18n;
    return server_name();
}

Lines LanternServerActivity::server_lines()
{
    // Whose server the family's data goes to is a parent's choice: the PIN first.
    const auto manage = [this](std::function<void()>) {
        klog::info("server", "Lantern server: connection asked");
        if (!pin_lock::confirm()) {
            klog::info("server", "Lantern server: refused, no PIN");
            return ui::refuse(pin_lock::refusal_text());
        }
        lantern_server_flow::manage(this->changed());
    };
    Line connect    = settings_lines::value("sv_connect", "server", "playguard/server/connect"_i18n, {}, manage);
    connect.applies = []() { return !connected(); };
    Line server     = settings_lines::value("sv_server", "server", "playguard/sync/connection"_i18n, server_name, manage);
    server.applies  = connected;
    Line again       = settings_lines::opens("sv_again", "refresh", kit_text::str("signin/retry"), {}, [this]() {
        klog::info("server", "Lantern server: asked again during its maintenance");
        lantern_server_flow::try_again(this->changed());
    });
    again.applies    = in_maintenance;
    Line terms       = settings_lines::opens("sv_terms", "shield", kit_text::str("terms/see"), {}, [this]() {
        klog::info("server", "Lantern server: what it requires asked");
        // Nothing owed any more (the server dropped it): the setting brings it back.
        if (lantern_server_flow::seen().owes) server_sharing_flow::terms(this->changed());
        else server_sharing_flow::open();
    });
    terms.applies    = terms_due;
    Line messages    = settings_lines::opens("sv_messages", "bell", "kit/messages/title"_i18n, message_links::detail, [this]() {
        klog::info("server", "Lantern server: messages asked");
        message_links::open(this->changed());
    });
    messages.applies = has_messages;
    messages.help    = "playguard/help/server_messages";
    Line backups     = settings_lines::opens("sv_backups", "lock", "playguard/server/backups"_i18n, []() {
        const int64_t last = server_backup_flow::last();
        return last > 0 ? server_card::ago(last) : "playguard/backup/tile_none"_i18n;
    }, [this]() {
        klog::info("server", "Lantern server: encrypted backups asked");
        server_backup_flow::open(this->changed());
    });
    backups.applies  = has_backups;
    backups.help     = "playguard/help/server_backups";
    // No PIN here: it is asked before a yes, not to look nor to stop.
    Line shared      = settings_lines::opens("sv_sharing", "eye", "kit/sharing/title"_i18n, {}, []() {
        klog::info("server", "Lantern server: what is shared asked");
        server_sharing_flow::open();
    });
    shared.applies   = has_sharing;
    shared.help      = "playguard/help/server_sharing";
    return { connect, server, again, terms, messages, backups, shared };
}

void LanternServerActivity::onContentAvailable()
{
    klog::info("server", "Lantern server: screen opened (line '{}')", this->focus);
    if (auto* frame = dynamic_cast<aurore::AppletFrame*>(this->getContentView())) frame->setTitle("playguard/server/title"_i18n);
    title->setText("playguard/server/off_title"_i18n);
    text->setSingleLine(false);
    this->rows = std::make_unique<settings_rows::Rows>(lines.getView(), this->server_lines());
    cadran::List(lines, lines).apply(this->rows->icons());
    this->refresh();
    aurore::View* first = this->focus.empty() ? nullptr : this->rows->cell(this->focus);
    if (!first || first->getVisibility() != aurore::Visibility::VISIBLE) first = lines->getDefaultFocus();
    if (first) aurore::Application::giveFocus(first);
    // What its flows do in the background (a backup sent, a message read).
    this->timer.setCallback([this]() { this->refresh(); });
    this->timer.start(3000);
}

void LanternServerActivity::onResume()
{
    aurore::Activity::onResume();
    if (this->rows) this->refresh();
    ui::keep_focus(this);   // after a dialog whose opener went (ui.hpp)
}

std::function<void()> LanternServerActivity::changed()
{
    return ui::guarded(this->alive, [this]() { this->refresh(); });
}

void LanternServerActivity::refresh()
{
    const std::string says = note();
    const bool        out  = signed_out();
    klog::verbose("server", "Lantern server: connected {}, signed out {}, maintenance {}, messages {}, backups {}, sharing {}", connected(), out,
                  in_maintenance(), has_messages(), has_backups(), has_sharing());
    ui::set_visible(title.getView(), !connected());
    ui::set_visible(text.getView(), !says.empty());
    text->setText(says);
    this->rows->refresh();
    this->rows->cell("sv_server")->detail->setThemeColor("textColor", out || held() ? "cadran/amber" : "cadran/text2");
    this->rows->cell("sv_backups")->detail->setThemeColor("textColor", notices::count_of({ "server_backup" }) > 0 ? "cadran/amber" : "cadran/text2");
    lantern_server_flow::look(this->changed());
    message_links::look(this->changed());
    // Found holding: what it requires, once a run, over this screen only.
    if (held() && lantern_server_flow::seen().owes && ui::on_top(this))
        server_sharing_flow::terms_once(lantern_server_flow::current()->uid, this->changed());
}
