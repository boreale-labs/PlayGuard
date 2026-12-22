// play_owners — which user account plays each homebrew, as a parent said it
// in PlayGuard: the console opens no account in a forwarder, so its play log
// cannot tell. One file per system (the accounts are that system's):
// nand/<system>/homebrew_owners.json, {"schema": 1, "titles":
// {"<16 hex>": {"account": "<32 hex>"}}, "since": "YYYY-MM-DD"}. A choice of PlayGuard's alone:
// nothing is written to the console's play data. No UI, no console calls:
// host-tested (tests/play_owners).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstdint>
#include <map>
#include <string>

#include <aurore/extern/nlohmann/json.hpp>

namespace play_owners
{

constexpr int SCHEMA = 1;

struct Owners
{
    // Title -> account (play_data::key_of: 32 hex digits, upper case).
    std::map<uint64_t, std::string> by_title;
    // A file of a newer schema: read as empty, never written over.
    bool newer = false;
    // The file as read: the keys this version does not know are kept.
    nlohmann::json document = nlohmann::json::object();
};

// "" and a text that is no JSON give no owner; an entry that is not a title
// ID with an account is left out.
Owners parse(const std::string& text);
std::string text(const Owners& owners);

// The account of `title`, "" none.
std::string of(const Owners& owners, uint64_t title);
// Gives `title` to `account` ("": to none). True when it changed.
bool set(Owners& owners, uint64_t title, const std::string& account);

// The day from which a finished day is published with the homebrews in their
// account's time (util/account_time): the first with any given, "" not noted
// yet. Forgotten when none is given any more.
std::string since(const Owners& owners);
// Notes `date` as that day when a homebrew is given and none is noted. True
// when it changed.
bool note_since(Owners& owners, const std::string& date);

}   // namespace play_owners
