// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "tab/backups_tab.hpp"

#include <iterator>
#include <vector>

#include <aurore/cadran/ui/cadran_frame.hpp>

#include "action/backup_flow.hpp"
#include "action/full_backup_flow.hpp"
#include "action/history_flow.hpp"
#include "action/notice_rules.hpp"
#include "activity/history_activity.hpp"
#include "activity/settings_activity.hpp"
#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/app_paths.hpp"
#include "util/config.hpp"
#include "util/klog.hpp"
#include "util/paths.hpp"
#include "util/perf.hpp"

using namespace aurore::literals;
using settings_lines::Line;
using settings_lines::Lines;

namespace
{
using After = std::function<void()>;

std::string keep_text(int keep)
{
    return keep == 0 ? "playguard/tools/backup_keep_all"_i18n : aurore::getStr("playguard/tools/backup_keep_n", keep);
}

void pick_keep(After after)
{
    std::vector<std::string> labels;
    int selected = 0;
    for (size_t i = 0; i < std::size(config::BACKUP_KEEP); i++) {
        labels.push_back(keep_text(config::BACKUP_KEEP[i]));
        if (config::BACKUP_KEEP[i] == config::get().backup_keep) selected = (int)i;
    }
    ui::pick("playguard/tools/backup_keep"_i18n, labels, selected, [after](int i) {
        klog::info("tab", "backups: backups kept {} -> {}", config::get().backup_keep, config::BACKUP_KEEP[i]);
        config::get().backup_keep = config::BACKUP_KEEP[i];
        ui::save_config();
        after();
    });
}

// Everything in one file. Saving only writes to the SD card: read-only mode has it too.
Lines full_lines()
{
    Line save = settings_lines::value("hs_full_save", "save", "playguard/full_backup/save"_i18n, {}, [](After after) {
        klog::info("tab", "backups: full backup asked");
        full_backup_flow::save_now(std::move(after));
    });
    save.help     = "playguard/help/full_backup";
    save.help_arg = paths::full_backups_dir();
    Line restore = settings_lines::value("hs_full_restore", "restore", "playguard/full_backup/restore"_i18n, {}, [](After after) {
        klog::info("tab", "backups: restore of a full backup asked");
        full_backup_flow::choose_and_restore(std::move(after));
    });
    restore.greyed = app::read_only;
    return { save, restore };
}
}   // namespace

BackupsTab::BackupsTab()
    : TabBase("xml/tab/backups.xml", false), list(this), rows(this->list.content(), this->menu())
{
    this->list.apply(this->rows.icons());
    // The bell's "no backup for 30 days" is fixed here.
    this->mark(this->rows.cell("hs_backup_save"), { "backup" });
}

Lines BackupsTab::menu()
{
    Line changes = settings_lines::opens("hs_changes", "history", "playguard/history/title"_i18n, []() {
        const size_t kept = history_flow::count();
        return kept ? std::to_string(kept) : std::string();
    }, []() {
        klog::debug("tab", "backups: changes list opened ({} entries)", history_flow::count());
        aurore::Application::pushActivity(new HistoryActivity());
    });

    // The newest backup's day, in amber once one is due (none yet, or none
    // for 30 days: the bell's "backup" entry). Saving one only writes to the
    // SD card: also offered in read-only mode.
    Line save = settings_lines::value("hs_backup_save", "save", "playguard/tools/backup_save"_i18n, []() {
        const std::vector<std::string>& backups = backup_flow::names();
        return backups.empty() ? "playguard/backup/tile_none"_i18n : notice_rules::backup_date(backups.front());
    }, [](After after) {
        klog::info("tab", "backups: backup save asked ({} kept, keep setting {})", backup_flow::names().size(), config::get().backup_keep);
        backup_flow::save_now();
        after();
    });
    save.todo     = []() { return notice_rules::backup_due(backup_flow::names(), ui::today_date()); };
    save.help     = "playguard/help/settings_backup";
    save.help_arg = paths::backups_dir();

    Line restore = settings_lines::value("hs_backup_restore", "restore", "playguard/tools/backup_restore"_i18n, []() {
        const size_t n = backup_flow::names().size();
        return n ? aurore::getStr("playguard/tools/backup_count", (int)n) : std::string();
    }, [](After after) {
        if (ui::refuse_read_only()) {
            klog::info("tab", "backups: restore refused (read-only)");
            return;
        }
        klog::info("tab", "backups: restore asked ({} backups)", backup_flow::names().size());
        backup_flow::choose_and_restore(std::move(after));
    });
    restore.greyed = app::read_only;
    restore.help   = "playguard/help/backup_restore";

    Line full = settings_lines::opens("hs_full", "file", "playguard/full_backup/section"_i18n, {}, []() {
        SettingsActivity::open({ .id = "full backup", .title = "playguard/full_backup/section"_i18n, .lines = full_lines() });
    });

    Line keep = settings_lines::value("hs_backup_keep", "folder", "playguard/tools/backup_keep"_i18n, []() { return keep_text(config::get().backup_keep); }, pick_keep);
    keep.help = "playguard/help/backup_keep";
    return { changes, save, restore, full, keep };
}

void BackupsTab::refresh()
{
    perf::Timed timed("Backups refresh");   // the diagnostic report's timings
    klog::debug("tab", "backups: refresh ({} changes, {} backups)", history_flow::count(), backup_flow::names().size());
    this->rows.refresh();
    this->list.sync();
    cadran::set_pill("");
}

aurore::View* BackupsTab::create()
{
    return new BackupsTab();
}
