// lantern_server_flow — the Lantern server PlayGuard talks to
// (action/server_in_use): what it offers this console, asked in the
// background, and its maintenance told on the bell. Adding, signing in to and
// removing servers is the kit's screen (action/server_screen).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <optional>
#include <string>

#include "lantern_kit/servers.hpp"
#include "util/app_backup.hpp"

namespace lantern_server_flow
{

// Once at start-up, after the migrations and before anything reads them: the
// servers this PlayGuard kept go to the list every Boréale app shares.
void share_servers();
// The one PlayGuard talks to (action/server_in_use).
std::optional<lantern_kit::Server> current();
std::string name_of(const lantern_kit::Server& server);   // its name, else its address

// The sign-in screen again, for a right this console did not have; `changed`
// once it closed.
void sign_in_again(std::function<void()> changed);

enum class Answer
{
    NOT_ASKED,
    ASKING,
    SILENT,       // no answer
    MAINTENANCE,  // it says it is in one, or said that it would be: nothing is wrong
    SIGNED_OUT,   // it no longer takes this console's access
    SUSPENDED,    // whoever runs it suspended the access: signing in again changes nothing
    AWAY,         // not called: what it requires was refused or stopped. Nothing is wrong
    READ,         // `offer` says what it has
};
struct Seen
{
    Answer            answer = Answer::NOT_ASKED;
    app_backup::Offer offer = app_backup::Offer::NONE;
};
// The last answer (UI thread).
const Seen& seen();
// Asks the server when it was not, when it did not answer a minute ago, once
// its maintenance is over, or when this app stopped or started calling it;
// `changed` once it did.
void look(std::function<void()> changed);
void forget_seen();   // it is asked again at the next look()
// The same, when the server used or its addresses are not those last asked.
void forget_if_changed();

// The main screen's start-up step: its maintenance told on the bell from now on
// (maintenance_flow). `see`: the server's page, which the bell's entry opens.
void watch_maintenance(std::function<void(const lantern_kit::Server&)> see);

}   // namespace lantern_server_flow
