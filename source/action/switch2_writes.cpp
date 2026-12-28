// switch2_writes — see switch2_writes.hpp.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/switch2_writes.hpp"

#include <aurore.hpp>

#include "app.hpp"
#include "ui/play_ui.hpp"
#include "util/klog.hpp"

using namespace aurore::literals;

namespace switch2_writes
{

namespace
{
template <typename Took> Result read_back(const char* what, Result rc, Took took)
{
    if (!app::switch2()) return rc;
    if (R_SUCCEEDED(rc)) {
        PctlStatus st;
        pctl_status_fetch(&st);
        if (!took(st)) rc = NXM_RC_NOT_APPLIED;
    }
    if (R_FAILED(rc)) klog::error("switch2", "write of {} failed: 0x{:08X}", what, (unsigned)rc);
    else klog::info("switch2", "write of {} done and read back", what);
    return rc;
}
}   // namespace

bool refuse()
{
    if (!app::switch2()) return false;
    klog::info("switch2", "refused: not available on a Switch 2");
    ui::info("playguard/common/switch2_blocked"_i18n);
    return true;
}

Result set_pin()
{
    const Result rc = pctl_set_pin();
    if (rc == NXM_RC_CANCELLED) return rc;
    return read_back("the PIN", rc, [](const PctlStatus& st) { return st.pin_length_ok && st.pin_length > 0; });
}

Result delete_all()
{
    return read_back("the deletion", pctl_delete_parental_controls(),
                     [](const PctlStatus& st) { return st.pin_length_ok && st.pin_length == 0; });
}

Result set_safety_level(u32 level)
{
    return read_back("the level", pctl_set_safety_level(level),
                     [level](const PctlStatus& st) { return st.safety_level_ok && st.safety_level == level; });
}

Result set_rating_org(u32 org)
{
    return read_back("the rating body", pctl_set_rating_org(org),
                     [org](const PctlStatus& st) { return st.rating_org_ok && st.rating_org == org; });
}

Result set_custom_settings(const PctlCustomSettings* s)
{
    return read_back("the custom settings", pctl_set_custom_settings(s), [s](const PctlStatus& st) {
        return st.settings_ok && st.settings.rating_age == s->rating_age &&
               st.settings.sns_post_restriction == s->sns_post_restriction &&
               st.settings.free_communication_restriction == s->free_communication_restriction;
    });
}

Result set_stereo_vision_restricted(bool restricted)
{
    return read_back("the VR mode", pctl_set_stereo_vision_restricted(restricted), [restricted](const PctlStatus& st) {
        return st.stereo_vision_ok && st.stereo_vision_restricted == restricted;
    });
}

}   // namespace switch2_writes
