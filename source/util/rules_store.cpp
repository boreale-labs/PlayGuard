// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "util/rules_store.hpp"

#include <algorithm>

#include "sync/sync_rules.h"
#include "util/paths.hpp"

namespace rules_store
{

std::string file()
{
    return paths::nand_dir() + "/rules.json";
}

namespace
{
std::function<void()> s_tell;
}

void on_saved(std::function<void()> tell)
{
    s_tell = std::move(tell);
}

void saved()
{
    if (s_tell) s_tell();
}

rules_file::Rules load()
{
    std::string text;
    if (!paths::read_file(file(), text)) return {};
    return rules_file::parse(text);
}

bool save(const rules_file::Rules& r, std::string* error)
{
    const std::string text = rules_file::format(r);
    if (text.empty()) {
        if (error) *error = "rules.json was written by a newer version";
        return false;
    }
    if (!paths::ensure_dir(paths::nand_dir())) {
        if (error) *error = "cannot create " + paths::nand_dir();
        return false;
    }
    if (!paths::atomic_write(file(), text, error)) return false;
    saved();
    return true;
}

namespace
{
uint16_t as_agent(uint16_t minutes)
{
    return minutes >= SYNC_RULES_WIRE_NOLIMIT ? SYNC_RULES_NOLIMIT : minutes;
}

SyncRulesState load_state()
{
    SyncRulesState s;
    std::string text;
    paths::read_file(state_file(), text);
    sync_rules_state_parse(&s, text.data(), text.size());
    return s;
}
}   // namespace

std::string state_file()
{
    return paths::nand_dir() + "/sync/rules_state.txt";
}

bool record_held(const rules_file::Rules& r, const uint16_t held[7], uint8_t set, std::string* error)
{
    SyncRulesState s = load_state();
    if (!sync_rules_state_may_write(&s)) {
        if (error) *error = "rules_state.txt was written by a newer version";
        return false;
    }
    SyncRules rules;
    sync_rules_clear(&rules);
    rules.valid = r.valid;
    rules.active = r.active;
    uint16_t days[7];
    for (int d = 0; d < 7; d++) {
        rules.nominal[d] = as_agent(r.nominal[d]);
        days[d] = as_agent(held[d]);
    }
    const SyncRulesState was = s;
    sync_rules_held(&s, &rules, days, set);
    if (std::equal(was.written, was.written + 7, s.written)) return true;
    char out[256];
    const size_t n = sync_rules_state_write(&s, out, sizeof(out));
    if (n == 0) {
        if (error) *error = "rules_state.txt is too long";
        return false;
    }
    if (!paths::ensure_dir(paths::nand_dir() + "/sync")) {
        if (error) *error = "cannot create " + paths::nand_dir() + "/sync";
        return false;
    }
    return paths::atomic_write(state_file(), std::string(out, n), error);
}

bool record_raised(const rules_file::Rules& r, int wd, uint16_t value, std::string* error)
{
    if (!r.valid || !r.active || wd < 0 || wd > 6) return true;
    SyncRulesState s = load_state();
    if (!sync_rules_state_may_write(&s)) {
        if (error) *error = "rules_state.txt was written by a newer version";
        return false;
    }
    SyncRules rules;
    sync_rules_clear(&rules);
    rules.valid = true;
    rules.active = true;
    for (int d = 0; d < 7; d++) rules.nominal[d] = as_agent(r.nominal[d]);
    SyncRulesPlan plan = {};
    plan.mask = (uint8_t)(1u << wd);
    plan.days[wd] = as_agent(value);
    sync_rules_wrote(&s, &rules, &plan);
    char out[256];
    const size_t n = sync_rules_state_write(&s, out, sizeof(out));
    if (n == 0) {
        if (error) *error = "rules_state.txt is too long";
        return false;
    }
    if (!paths::ensure_dir(paths::nand_dir() + "/sync")) {
        if (error) *error = "cannot create " + paths::nand_dir() + "/sync";
        return false;
    }
    return paths::atomic_write(state_file(), std::string(out, n), error);
}

uint8_t lowered(const uint16_t week[7])
{
    const SyncRulesState s = load_state();
    uint8_t set = 0;
    for (int d = 0; d < 7; d++)
        if (s.written[d] != SYNC_RULES_NONE && s.written[d] == as_agent(week[d])) set |= (uint8_t)(1u << d);
    return set;
}

}   // namespace rules_store
