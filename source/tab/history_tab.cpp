// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "tab/history_tab.hpp"

#include <vector>

#include <aurore/cadran/ui/cadran_frame.hpp>

#include "action/backup_flow.hpp"
#include "action/full_backup_flow.hpp"
#include "action/history_flow.hpp"
#include "action/lantern_server_flow.hpp"
#include "action/message_links.hpp"
#include "action/notice_rules.hpp"
#include "action/pin_lock.hpp"
#include "action/server_backup_flow.hpp"
#include "action/server_sharing_flow.hpp"
#include "activity/history_activity.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "util/app_paths.hpp"
#include "util/paths.hpp"
#include "util/perf.hpp"
#include "view/server_card.hpp"
#include "view/setting_help.hpp"

using namespace aurore::literals;

namespace
{
std::string keep_text(int keep)
{
    return keep == 0 ? "playguard/tools/backup_keep_all"_i18n : aurore::getStr("playguard/tools/backup_keep_n", keep);
}
}   // namespace

HistoryTab::HistoryTab()
    : TabBase("xml/tab/history.xml", false), list(this)
{
    // The bell's "no backup for 30 days" is fixed here.
    this->mark(backup_save.getView(), { "backup" });
    changes->registerClickAction([](aurore::View*) {
        klog::debug("tab", "history: changes list opened ({} entries)", history_flow::count());
        aurore::Application::pushActivity(new HistoryActivity());
        return true;
    });
    // Saving a backup only writes to the SD card: also offered in read-only mode.
    backup_save->registerClickAction([this](aurore::View*) {
        klog::info("tab", "history: backup save asked ({} kept, keep setting {})", backup_flow::names().size(),
                   config::get().backup_keep);
        backup_flow::save_now();
        this->refresh();
        return true;
    });
    backup_restore->registerClickAction([this](aurore::View*) {
        if (ui::refuse_read_only()) {
            klog::info("tab", "history: restore refused (read-only)");
            return true;
        }
        klog::info("tab", "history: restore asked ({} backups)", backup_flow::names().size());
        backup_flow::choose_and_restore(this->refresher());
        return true;
    });
    backup_keep->registerClickAction([this](aurore::View*) {
        std::vector<std::string> labels;
        int selected = 0;
        for (size_t i = 0; i < sizeof(config::BACKUP_KEEP) / sizeof(config::BACKUP_KEEP[0]); i++) {
            labels.push_back(keep_text(config::BACKUP_KEEP[i]));
            if (config::BACKUP_KEEP[i] == config::get().backup_keep) selected = (int)i;
        }
        ui::pick("playguard/tools/backup_keep"_i18n, labels, selected, [this](int i) {
            klog::info("tab", "history: backups kept {} -> {}", config::get().backup_keep, config::BACKUP_KEEP[i]);
            config::get().backup_keep = config::BACKUP_KEEP[i];
            ui::save_config();
            this->refresh();
        });
        return true;
    });

    full_save->registerClickAction([this](aurore::View*) {
        klog::info("tab", "history: full backup asked");
        full_backup_flow::save_now(this->refresher());
        return true;
    });
    full_restore->registerClickAction([this](aurore::View*) {
        klog::info("tab", "history: restore of a full backup asked");
        full_backup_flow::choose_and_restore(this->refresher());
        return true;
    });

    server_note->setSingleLine(false);
    this->mark(server_backups.getView(), { "server_backup" });
    server->registerClickAction([this](aurore::View*) {
        klog::info("tab", "history: Lantern server asked");
        if (!pin_lock::confirm()) {
            klog::info("tab", "history: Lantern server refused: no PIN");
            ui::refuse(pin_lock::refusal_text());
            return true;
        }
        lantern_server_flow::manage(this->refresher());
        return true;
    });
    server_backups->registerClickAction([this](aurore::View*) {
        klog::info("tab", "history: encrypted backups asked");
        server_backup_flow::open(this->refresher());
        return true;
    });

    server_messages->registerClickAction([this](aurore::View*) {
        klog::info("tab", "history: messages of the server asked");
        message_links::open(this->refresher());
        return true;
    });

    // No PIN here: it is asked before a yes, not to look nor to stop.
    server_sharing->registerClickAction([](aurore::View*) {
        klog::info("tab", "history: what is shared with the server asked");
        server_sharing_flow::open();
        return true;
    });

    this->list.tiles({ { "hs_changes", "history" }, { "hs_last_backup", "save" } }, false);
    this->list.apply({ { "hs_backup_save", "save" }, { "hs_backup_restore", "restore" },
                       { "hs_backup_keep", "folder" }, { "hs_full_save", "save" }, { "hs_full_restore", "restore" },
                       { "hs_server", "server" }, { "hs_server_backups", "lock" }, { "hs_server_messages", "bell" },
                       { "hs_server_sharing", "eye" } });
    // What is in each file and where it goes, on ZL or a touch on its mark.
    setting_help::attach(backup_save.getView(), "playguard/help/settings_backup", "", paths::backups_dir());
    setting_help::attach(full_save.getView(), "playguard/help/full_backup", "", paths::full_backups_dir());
}

void HistoryTab::refresh()
{
    perf::Timed timed("History refresh");   // the diagnostic report's timings
    const size_t n = history_flow::count();
    klog::verbose("tab", "history: refresh ({} changes)", n);
    ui::set_detail(changes, std::to_string(n));

    // The newest backup's day, with a warning once one is due (none yet, or
    // none for 30 days: the bell's "backup" entry), a check otherwise.
    const std::vector<std::string>& backups = backup_flow::names();
    const bool due = notice_rules::backup_due(backups, ui::today_date());
    ui::set_detail(last_backup, backups.empty() ? "playguard/backup/tile_none"_i18n
                                                : notice_rules::backup_date(backups.front()));
    ui::tile_tone(last_backup, due);
    klog::debug("tab", "history: {} backups, newest {}, backup due {}", backups.size(),
                backups.empty() ? std::string("none") : backups.front(), due);

    backup_keep->setDetailText(keep_text(config::get().backup_keep));
    backup_restore->setDetailText(backups.empty() ? "" : aurore::getStr("playguard/tools/backup_count", (int)backups.size()));
    // Read-only: restoring would write; it stays in sight, greyed.
    ui::show_writable(backup_restore, !app::read_only());
    ui::show_writable(full_restore, !app::read_only());
    this->show_server();
    this->list.sync();
    cadran::set_pill("");
}

// The Lantern server, and what it offers: nothing is named that it has not
// said it has.
void HistoryTab::show_server()
{
    using lantern_server_flow::Answer;
    const auto mine = lantern_server_flow::current();
    const auto& seen = lantern_server_flow::seen();
    const bool offered = server_backup_flow::shown();
    const bool signed_out = mine && (mine->uid.empty() || seen.answer == Answer::SIGNED_OUT);
    ui::set_detail(server, !mine ? "playguard/server/not_connected"_i18n
                           : signed_out ? "playguard/server/signed_out"_i18n
                                        : lantern_server_flow::name_of(*mine));
    ui::set_visible(server_backups, offered);
    const int64_t last = server_backup_flow::last();
    server_backups->setDetailText(last > 0 ? server_card::ago(last) : "playguard/backup/tile_none"_i18n);
    const bool messages = !signed_out && message_links::shown();
    ui::set_visible(server_messages, messages);
    server_messages->setDetailText(message_links::detail());
    const bool sharing = !signed_out && seen.sharing != sharing::Offer::NONE;
    ui::set_visible(server_sharing, sharing);
    server_note->setText(!mine ? "playguard/server/connect_why"_i18n
                         : offered ? "playguard/server/note_backups"_i18n
                         : messages ? "playguard/server/note_messages"_i18n
                         : sharing ? "playguard/server/note_sharing"_i18n
                         : seen.answer == Answer::READ ? "playguard/server/note_nothing"_i18n
                         : seen.answer == Answer::SILENT ? "playguard/server/note_silent"_i18n
                         : signed_out ? "playguard/server/note_signed_out"_i18n
                                      : "playguard/server/note_asking"_i18n);
    klog::debug("tab", "history: server {}, backups {}, messages {}", !mine ? "none" : signed_out ? "signed out" : "connected",
                offered ? "shown" : "not shown", messages ? "shown" : "not shown");
    lantern_server_flow::look(this->refresher());
    message_links::look(this->refresher());
}

aurore::View* HistoryTab::create()
{
    return new HistoryTab();
}
