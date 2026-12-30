// lantern_server_flow — PlayGuard's Lantern server: found on the network or
// typed, signed in to on the kit's screen, disconnected (it then withdraws
// this console's access). One at a time, in the
// kit's servers.json. And what that server offers this console, asked in the
// background: a screen names only what is there.
//
// The callers ask for the PIN: whose server the family's data goes to is a
// parent's choice.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <functional>
#include <optional>
#include <string>

#include "lantern_kit/servers.hpp"
#include "util/app_backup.hpp"
#include "util/sharing.hpp"

namespace lantern_server_flow
{

// Once at start-up, after the migrations and before anything reads them: the
// servers this PlayGuard kept go to the list every Boréale app shares.
void share_servers();
// The one PlayGuard talks to (action/server_in_use).
std::optional<lantern_kit::Server> current();
std::string name_of(const lantern_kit::Server& server);   // its name, else its address

// Connects one when there is none, else what can be done with it. `changed`:
// on the UI thread, after a change.
void manage(std::function<void()> changed);
// The sign-in screen again, for a right this console did not have; `changed`
// once it closed. The access it takes the place of is withdrawn there.
void sign_in_again(std::function<void()> changed);

enum class Answer
{
    NOT_ASKED,
    ASKING,
    SILENT,       // no answer
    MAINTENANCE,  // it says it is in one, or said that it would be: nothing is wrong
    SIGNED_OUT,   // it no longer takes this console's access
    AWAY,         // not called: what it requires was refused or stopped. Nothing is wrong
    READ,         // `offer` says what it has
};
struct Seen
{
    Answer            answer = Answer::NOT_ASKED;
    app_backup::Offer offer = app_backup::Offer::NONE;
    // Whether there is something to share with it, or to stop: told without an
    // answer too.
    sharing::Offer    sharing = sharing::Offer::NONE;
    // It requires more than was agreed to (server_sharing_flow::Standing).
    bool              held = false;
    bool              owes = false;
};
// The last answer (UI thread).
const Seen& seen();
// Asks the server when it was not, when it did not answer or held this app a
// minute ago, once its maintenance is over, or when this app stopped or started
// calling it; `changed` once it did.
void look(std::function<void()> changed);
void forget_seen();   // it is asked again at the next look()

// The main screen's start-up step: its maintenance told on the bell from now on
// (maintenance_flow). `see`: the server's screen, which the bell's entry opens.
void watch_maintenance(std::function<void()> see);
// What is known of one: under way, else planned ahead, in a sentence with the
// operator's words; "" without one.
bool        in_maintenance();
std::string maintenance_note();
// "Try again": the server is asked now; `changed` once it answered.
void        try_again(std::function<void()> changed);

}   // namespace lantern_server_flow
