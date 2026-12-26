// ProtectionScreen — the short screens behind Protection's lines, each one a
// few lines (boreale-kit's settings_lines), read again after every change:
//   * Advanced: locking the console again after a change made with a temporary
//     unlock and, last and apart, deleting the PIN and every restriction;
//   * Custom settings (from Age restrictions): the Custom level's age limit,
//     social media posts and communication;
//   * Rules (from Protected homebrew): the pause after refused PINs, how long
//     the opening screen stays, the week's openings.
// Copyright (C) 2026 JigSawFr, (C) 2026 Taylor.  GPLv3-or-later (see LICENSE).
#pragma once

#include <aurore.hpp>
#include <aurore/cadran/ui/guarded.hpp>
#include <functional>
#include <memory>
#include <string>

#include "action/settings_rules.hpp"
#include "util/pctl_ops_c.hpp"
#include "view/settings_rows.hpp"

class ProtectionScreen : public aurore::Activity
{
  public:
    CONTENT_FROM_XML_RES("activity/settings.xml");

    enum class Kind
    {
        ADVANCED,
        CUSTOM_LEVEL,
        HOMEBREW_RULES,
    };
    explicit ProtectionScreen(Kind which) : kind(which) {}

    void onContentAvailable() override;
    void onResume() override;

  private:
    Kind       kind;
    PctlStatus st = {};   // Custom's settings and Advanced's state, as last read
    settings_rules::Erasable erasable = settings_rules::Erasable::UNKNOWN;
    std::unique_ptr<settings_rows::Rows> rows;
    std::shared_ptr<bool> pickers = std::make_shared<bool>(true);   // the homebrews' pickers stop with the screen
    ui::Alive alive = ui::make_alive();

    settings_lines::Lines advanced_lines();
    settings_lines::Lines custom_lines();
    settings_lines::Lines rules_lines();
    void refresh();
    // refresh(), once a flow is over: nothing if the screen is gone by then.
    std::function<void()> refresher() { return ui::guarded(this->alive, [this]() { this->refresh(); }); }

    void pick_age();
    // `loosens`: what the change allows; asked first when not empty (B or
    // Cancel puts the switch back). Tightening applies at once.
    void write_custom(const PctlCustomSettings& s, const std::string& loosens);
    // Writes them (1036 applies only while the level is Custom).
    void apply_custom(const PctlCustomSettings& s);

    AURORE_BIND(aurore::Box, root, "set_root");
};
