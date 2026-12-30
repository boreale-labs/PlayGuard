// The desktop build's console_info readers: a Switch OLED on Wi-Fi, in
// handheld mode, on its charger, its values overridable for the smoke tests:
// PLAYGUARD_SIM_MODEL (a SetSysProductModel number, 6 by default),
// PLAYGUARD_SIM_BATTERY_PCT (percent; "none" unknown), PLAYGUARD_SIM_BATTERY
// (on battery), PLAYGUARD_SIM_DOCKED, PLAYGUARD_SIM_NETWORK ("wifi",
// "ethernet", "none"), PLAYGUARD_SIM_SD_FREE_MB.
// The parsing (console_info_pure.c) is the real one.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "../core/console_info.h"
#include "core/sim_env.h"

// PLAYGUARD_SIM_KAIHEN: "old" (a kaiHEN before 1.0.0), "restart" (1.0.0 on the
// card, an older one running), any other value that is on: 1.0.0.
ConsoleKaihen console_kaihen_support_read(void)
{
    if (!sim_env_flag("PLAYGUARD_SIM_KAIHEN")) return ConsoleKaihen_Unknown;
    const char *v = sim_env("PLAYGUARD_SIM_KAIHEN");
    if (!strcmp(v, "old")) return ConsoleKaihen_Old;
    return !strcmp(v, "restart") ? ConsoleKaihen_Restart : ConsoleKaihen_Ok;
}

void console_live_read(ConsoleLive *out)
{
    console_live_init(out);
    out->model = console_model_of((int)sim_env_int("PLAYGUARD_SIM_MODEL", 6, 0, 99));
    snprintf(out->nickname, sizeof(out->nickname), "%s", "PlayGuard's Switch");
    snprintf(out->region, sizeof(out->region), "%s", "eur");
    const char *pct = sim_env("PLAYGUARD_SIM_BATTERY_PCT");
    out->battery_pct = pct && !strcmp(pct, "none") ? -1 : (int)sim_env_int("PLAYGUARD_SIM_BATTERY_PCT", 87, 0, 100);
    out->charger = out->battery_pct < 0 ? -1 : sim_env_flag("PLAYGUARD_SIM_BATTERY") ? 0 : 1;
    out->docked = sim_env_flag("PLAYGUARD_SIM_DOCKED") ? 1 : 0;
    out->temperature_c = 41;
    const char *net = sim_env("PLAYGUARD_SIM_NETWORK");
    out->network = !net || !strcmp(net, "wifi") ? 1 : !strcmp(net, "ethernet") ? 2 : 0;
    if (out->network > 0) snprintf(out->ip, sizeof(out->ip), "%s", "192.168.1.20");
    if (out->network == 1) {
        out->wifi_bars = 3;
        snprintf(out->ssid, sizeof(out->ssid), "%s", "Maison");
    }
    // Started five hours ago, to the minute (stable from one document to the next).
    out->uptime_s = 5 * 3600 + (uint64_t)(time(NULL) % 60);
    if (sim_env_flag("PLAYGUARD_SIM_KAIHEN")) {   // a Switch 2 under kaiHEN
        const ConsoleKaihen support = console_kaihen_support_read();
        const bool          dated = support == ConsoleKaihen_Old;   // Sean's last dated release
        out->model = ConsoleModel_Switch2;
        snprintf(out->kaihen, sizeof(out->kaihen), "%s", dated ? "20261219.1" : "1.0.0");
        snprintf(out->kaihen_fork, sizeof(out->kaihen_fork), "%s", dated ? "sean" : "unknown");
        out->kaihen_support = (uint8_t)support;
    }
}

void console_nickname_read(char out[0x80])
{
    snprintf(out, 0x80, "%s", "PlayGuard's Switch");
}

void console_space_read(ConsoleSpace *sd, ConsoleSpace *nand)
{
    sd->total_mb = 59640;
    sd->free_mb = sim_env_int("PLAYGUARD_SIM_SD_FREE_MB", 21344, 0, 1LL << 40);
    nand->total_mb = 26592;
    nand->free_mb = 18470;
}
