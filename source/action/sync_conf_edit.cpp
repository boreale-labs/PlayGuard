// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/sync_conf_edit.hpp"
#include "action/link_seal_flow.hpp"

#include <optional>
#include <string>

#include <aurore.hpp>

#include "action/pin_lock.hpp"
#include "action/sync_flow.hpp"
#include "ui/play_ui.hpp"
#include "util/sync_files.hpp"

using namespace aurore::literals;

namespace sync_conf_edit
{
namespace
{
std::optional<SyncConf> s_writing;   // the last change, until it is written
unsigned                s_turn = 0;
}   // namespace

SyncConf current() { return s_writing ? *s_writing : sync_files::load(); }

bool commit(const SyncConf& current, const SyncConf& next, const ui::Weak& screen,
            std::function<void(const SyncConf&)> show)
{
    // The link can change the console: the same PIN as a console change.
    if (!pin_lock::allow_change()) {
        ui::notify(pin_lock::refusal_text());
        show(current);
        return false;
    }
    show(next);
    s_writing           = next;
    const unsigned turn = ++s_turn;
    // Written off the UI thread, then the link (and the agent) read it again.
    ui::write_later("sync.conf", [screen, next, show, turn]() {
        std::string error;
        const bool saved = sync_files::save(next, &error);
        aurore::sync([screen, saved, error, show, turn]() {
            if (turn == s_turn) s_writing.reset();
            const auto reread = ui::guarded(screen, [show]() { show(sync_conf_edit::current()); });
            if (!saved) {
                ui::error("playguard/sync/save_err"_i18n + " — " + error);
                reread();
                return;
            }
            reread();
            link_seal_flow::settle();   // a password just typed, sealed
            sync_files::export_nro_state();
            sync_flow::reload();
        });
    }, "sync.conf");
    return true;
}
}   // namespace sync_conf_edit
