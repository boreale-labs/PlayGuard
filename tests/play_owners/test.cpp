// Host tests for util/play_owners.hpp: who plays each homebrew, as saved.
#include "check.h"
#include <string>

#include "util/play_owners.hpp"

static const std::string ANA(32, 'A'), LEO = "0123456789ABCDEF0123456789ABCDEF";
static constexpr uint64_t SPHAIRA = 0x050537E2542E2000ULL, OTHER = 0x0505A1B2C3D4E000ULL;

static void test_round_trip()
{
    play_owners::Owners o = play_owners::parse("");
    CHECK(o.by_title.empty() && !o.newer);
    CHECK(play_owners::set(o, SPHAIRA, ANA));
    CHECK(!play_owners::set(o, SPHAIRA, ANA));       // no change
    CHECK(play_owners::set(o, OTHER, LEO));
    CHECK(!play_owners::set(o, 0, ANA));
    CHECK(!play_owners::set(o, OTHER, "nobody"));    // no account
    const play_owners::Owners again = play_owners::parse(play_owners::text(o));
    CHECK(play_owners::of(again, SPHAIRA) == ANA && play_owners::of(again, OTHER) == LEO);
    CHECK(play_owners::of(again, 1).empty());
    CHECK(play_owners::set(o, SPHAIRA, ""));
    CHECK(!play_owners::set(o, SPHAIRA, ""));
    CHECK(play_owners::parse(play_owners::text(o)).by_title.size() == 1);
}

static void test_bad_input()
{
    CHECK(play_owners::parse("not json").by_title.empty());
    CHECK(play_owners::parse("[1]").by_title.empty());
    CHECK(play_owners::parse("{\"schema\": 1, \"titles\": 3}").by_title.empty());
    const play_owners::Owners o = play_owners::parse(
        "{\"schema\": 1, \"titles\": {\"xyz\": {\"account\": \"" + ANA + "\"}, \"050537E2542E2000\": \"" + ANA + "\","
        " \"0505A1B2C3D4E000\": {\"account\": \"short\"}, \"0505A1B2C3D4F000\": {\"account\": \"" + LEO + "\"}}}");
    CHECK(o.by_title.size() == 1 && play_owners::of(o, 0x0505A1B2C3D4F000ULL) == LEO);
}

// The day the published days count from: noted once, gone with the last homebrew given.
static void test_since()
{
    play_owners::Owners o;
    CHECK(!play_owners::note_since(o, "2026-10-08"));   // nothing given
    CHECK(play_owners::set(o, SPHAIRA, ANA));
    CHECK(!play_owners::note_since(o, ""));
    CHECK(play_owners::note_since(o, "2026-10-08") && !play_owners::note_since(o, "2026-10-09"));
    CHECK(play_owners::set(o, OTHER, LEO) && play_owners::set(o, SPHAIRA, ""));
    play_owners::Owners again = play_owners::parse(play_owners::text(o));
    CHECK(play_owners::since(again) == "2026-10-08");
    CHECK(play_owners::set(again, OTHER, "") && play_owners::since(again).empty());
    CHECK(play_owners::parse(play_owners::text(again)).document.count("since") == 0);
}

// An account deleted from the console: what it was given goes back to nobody.
static void test_account_gone()
{
    play_owners::Owners o;
    CHECK(play_owners::set(o, SPHAIRA, ANA) && play_owners::set(o, OTHER, LEO) && play_owners::note_since(o, "2026-10-08"));
    CHECK(play_owners::keep_accounts(o, { ANA, LEO }) == 0);
    CHECK(play_owners::keep_accounts(o, {}) == 0);   // accounts not read: nobody is forgotten
    CHECK(o.by_title.size() == 2);
    CHECK(play_owners::keep_accounts(o, { LEO }) == 1);
    CHECK(play_owners::of(o, SPHAIRA).empty() && play_owners::of(o, OTHER) == LEO && play_owners::since(o) == "2026-10-08");
    CHECK(play_owners::keep_accounts(o, { ANA }) == 1);
    CHECK(o.by_title.empty() && play_owners::since(o).empty());
}

// A forwarder made again under the same name goes to who has the others.
static void test_same_homebrew()
{
    constexpr uint64_t AGAIN = 0x0505A1B2C3D4F000ULL;
    play_owners::Owners o;
    CHECK(play_owners::give_alike(o, { SPHAIRA, AGAIN }) == 0);   // given to nobody
    CHECK(play_owners::set(o, SPHAIRA, ANA));
    CHECK(play_owners::give_alike(o, { AGAIN, SPHAIRA }) == 1 && play_owners::of(o, AGAIN) == ANA);
    CHECK(play_owners::give_alike(o, { AGAIN, SPHAIRA }) == 0);
    CHECK(play_owners::set(o, OTHER, LEO));
    CHECK(play_owners::give_alike(o, { SPHAIRA, OTHER }) == 0 && play_owners::of(o, OTHER) == LEO);   // its own stays
    CHECK(play_owners::give_alike(o, {}) == 0);
}

static void test_schema()
{
    // Unknown keys stay, at the top and in an entry.
    play_owners::Owners o = play_owners::parse("{\"schema\": 1, \"later\": 7, \"titles\": {\"050537E2542E2000\": {\"account\": \"" + ANA +
                                               "\", \"since\": 5}}}");
    CHECK(play_owners::set(o, SPHAIRA, LEO));
    const nlohmann::json j = nlohmann::json::parse(play_owners::text(o));
    CHECK(j["schema"] == play_owners::SCHEMA && j["later"] == 7);
    CHECK(j["titles"]["050537E2542E2000"]["since"] == 5 && j["titles"]["050537E2542E2000"]["account"] == LEO);
    // A newer schema: read as empty, and nothing can be set.
    play_owners::Owners newer = play_owners::parse("{\"schema\": 2, \"titles\": {\"050537E2542E2000\": {\"account\": \"" + ANA + "\"}}}");
    CHECK(newer.newer && newer.by_title.empty());
    CHECK(!play_owners::set(newer, SPHAIRA, LEO));
    CHECK(play_owners::keep_accounts(newer, { LEO }) == 0 && play_owners::give_alike(newer, { SPHAIRA, OTHER }) == 0);
}

int main()
{
    test_round_trip();
    test_bad_input();
    test_since();
    test_account_gone();
    test_same_homebrew();
    test_schema();
    return CHECK_DONE("play_owners tests passed");
}
