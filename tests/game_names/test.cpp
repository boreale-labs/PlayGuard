// Host tests for util/game_names.hpp: the names a parent chose, as saved.
#include "check.h"
#include "fs.hpp"
#include "temp_dir.hpp"
#include <string>
#include <sys/stat.h>

#include "util/choices_file.hpp"
#include "util/game_covers.hpp"
#include "util/game_names.hpp"
#include "util/play_owners.hpp"

static constexpr uint64_t KART = 0x0100000000010000ULL, BOX = 0x050537E2542E2000ULL, BOX2 = 0x0505A1B2C3D4E000ULL;

static void test_round_trip()
{
    game_names::Names n = game_names::parse("");
    CHECK(n.by_title.empty() && !n.newer);
    CHECK(game_names::set(n, KART, "  Dad's   racing game ", "Star Kart"));
    CHECK(!game_names::set(n, KART, "Dad's racing game", "Star Kart"));   // no change
    CHECK(!game_names::set(n, 0, "Name", ""));
    CHECK(!game_names::set(n, BOX, " \n ", ""));                          // nothing typed
    CHECK(game_names::set(n, BOX, "Été ★ 夏", ""));                       // a game with no name of its own
    const game_names::Names again = game_names::parse(game_names::text(n));
    CHECK(game_names::of(again, KART) == "Dad's racing game" && again.by_title.at(KART).original == "Star Kart");
    CHECK(game_names::of(again, BOX) == "Été ★ 夏" && again.by_title.at(BOX).original.empty());
    CHECK(game_names::of(again, 1).empty());
    CHECK(game_names::clear(n, KART) && !game_names::clear(n, KART));
    CHECK(game_names::parse(game_names::text(n)).by_title.size() == 1);
}

static void test_clean()
{
    CHECK(game_names::clean("a\tb\x01 c") == "a b c");
    CHECK(game_names::clean("\xFF" "a\xC3") == "a");   // broken UTF-8 left out
    std::string longest;
    for (int i = 0; i < 100; i++) longest += "é";
    CHECK(game_names::clean(longest).size() == 2 * game_names::MAX_NAME);
    // A name of the game's own that is not UTF-8 is written all the same.
    game_names::Names n;
    CHECK(game_names::set(n, KART, "Kart", "Kart \xC3"));
    CHECK(game_names::of(game_names::parse(game_names::text(n)), KART) == "Kart");
}

static void test_original()
{
    game_names::Names n;
    CHECK(game_names::set(n, BOX, "Files", "Sample Box"));
    CHECK(game_names::set(n, KART, "Race", ""));
    // Its forwarder made again: another title ID, the same name.
    CHECK(game_names::of_original(n, " sample  BOX") == "Files");
    CHECK(game_names::of_original(n, "").empty() && game_names::of_original(n, "Files").empty());
    CHECK(game_names::set(n, BOX2, "Files", "sample box"));
    CHECK((game_names::titles_of(n, { "sample box" }) == std::set<uint64_t>{ BOX, BOX2 }));
    CHECK(game_names::titles_of(n, { "" }).empty());
}

static void test_bad_input()
{
    CHECK(game_names::parse("not json").by_title.empty());
    CHECK(game_names::parse("[1]").by_title.empty());
    CHECK(game_names::parse("{\"schema\": 1, \"titles\": 3}").by_title.empty());
    const game_names::Names n = game_names::parse(
        "{\"titles\": {\"xyz\": {\"name\": \"A\"}, \"0100000000010000\": \"B\", \"050537E2542E2000\": {\"name\": 4},"
        " \"0505A1B2C3D4E000\": {\"name\": \"C\", \"original\": 5}}}");
    CHECK(n.by_title.size() == 1 && game_names::of(n, BOX2) == "C" && n.by_title.at(BOX2).original.empty());
}

static void test_schema()
{
    // Unknown keys stay, at the top and in an entry.
    game_names::Names n = game_names::parse(
        "{\"schema\": 1, \"later\": 7, \"titles\": {\"0100000000010000\": {\"name\": \"A\", \"cover\": 5}}}");
    CHECK(game_names::set(n, KART, "B", "Star Kart"));
    const nlohmann::json j = nlohmann::json::parse(game_names::text(n));
    CHECK(j["schema"] == game_names::SCHEMA && j["later"] == 7);
    CHECK(j["titles"]["0100000000010000"]["cover"] == 5 && j["titles"]["0100000000010000"]["name"] == "B");
    // A newer schema: read as empty, and nothing can be set.
    game_names::Names newer = game_names::parse("{\"schema\": 2, \"titles\": {\"0100000000010000\": {\"name\": \"A\"}}}");
    CHECK(newer.newer && newer.by_title.empty());
    CHECK(!game_names::set(newer, KART, "B", "") && !game_names::clear(newer, KART));
}

// A damaged file is kept as .bad: the next choice writes a new one.
template <class T> static void damaged_kept(const char* name, T (*parse)(const std::string&))
{
    TempDir tmp(name, TempDir::Enter);
    const std::string file = "choices.json", cut = "{\"schema\": 1, \"titles\": {\"01000000000";
    fs::write(file, cut);
    T c = choices_file::read(file, parse);
    CHECK(c.damaged && !c.newer && c.by_title.empty());
    CHECK(!fs::exists(file) && fs::read(file + ".bad") == cut);
    // Nothing there, or nothing in it: nothing to keep.
    CHECK(!choices_file::read(file, parse).damaged);
    fs::write(file, "");
    CHECK(!choices_file::read(file, parse).damaged && fs::exists(file) && fs::read(file + ".bad") == cut);
    // A good one, or a newer version's, stays in place.
    fs::write(file, "{\"schema\": 99}");
    CHECK(choices_file::read(file, parse).newer && fs::exists(file));
    // One that cannot be put aside is not written over either.
    REQUIRE(mkdir("choices.json.bad.1", 0755) == 0);
    fs::write("choices.json.bad.1/x", "");
    fs::write(file, cut);
    CHECK(choices_file::read(file, parse).newer && fs::read(file) == cut);
}

int main()
{
    damaged_kept("names_bad", game_names::parse);
    damaged_kept("owners_bad", play_owners::parse);
    damaged_kept("covers_bad", game_covers::parse);
    test_round_trip();
    test_clean();
    test_original();
    test_bad_input();
    test_schema();
    return CHECK_DONE("game_names tests passed");
}
