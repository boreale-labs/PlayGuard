// Host tests for util/game_covers.hpp: the pictures a parent chose, as saved,
// and their copies.
#include "check.h"
#include <string>

#include "temp_dir.hpp"
#include "util/game_covers.hpp"
#include "util/paths.hpp"

using game_covers::Cover;
using game_covers::Covers;

static constexpr uint64_t KART = 0x0100000000010000ULL, BOX = 0x050537E2542E2000ULL, BOX2 = 0x0505A1B2C3D4E000ULL;

static void test_round_trip()
{
    Covers c = game_covers::parse("");
    CHECK(c.by_title.empty() && !c.newer);
    CHECK(game_covers::set(c, KART, { "sdmc:/config/playguard/icons/Été.png", 75, "Star Kart" }));
    CHECK(!game_covers::set(c, 0, { "sdmc:/a.png", 50, "" }) && !game_covers::set(c, BOX, { "", 50, "" }));
    CHECK(game_covers::set(c, BOX, { "sdmc:/b.jpg", 50, "" }));   // a game with no name of its own
    const Covers again = game_covers::parse(game_covers::text(c));
    CHECK(again.by_title.size() == 2);
    const Cover& kart = again.by_title.at(KART);
    CHECK(kart.picture == "sdmc:/config/playguard/icons/Été.png" && kart.x == 75 && kart.original == "Star Kart");
    CHECK(again.by_title.at(BOX).original.empty());
    CHECK(game_covers::clear(c, KART) && !game_covers::clear(c, KART));
    CHECK(game_covers::parse(game_covers::text(c)).by_title.size() == 1);
    // A file name that is not UTF-8 is written all the same.
    CHECK(game_covers::set(c, KART, { "sdmc:/\xC3.png", 50, "" }));
    CHECK(game_covers::parse(game_covers::text(c)).by_title.size() == 2);
}

static void test_find()
{
    Covers c;
    CHECK(game_covers::set(c, BOX, { "sdmc:/b.jpg", 50, "Sample Box" }));
    CHECK(game_covers::set(c, KART, { "sdmc:/k.jpg", 50, "" }));
    CHECK(game_covers::find(c, BOX) == BOX && game_covers::find(c, BOX2) == 0);
    // Its forwarder made again: another title ID, the same name.
    CHECK(game_covers::find(c, BOX2, " sample  BOX") == BOX);
    CHECK(game_covers::find(c, BOX2, "") == 0 && game_covers::find(c, BOX2, "Other") == 0);
    CHECK((game_covers::titles_of(c, { "sample box" }) == std::set<uint64_t>{ BOX }));
    CHECK(game_covers::titles_of(c, { "" }).empty());
}

static void test_bad_input()
{
    CHECK(game_covers::parse("not json").by_title.empty());
    CHECK(game_covers::parse("[1]").by_title.empty());
    CHECK(game_covers::parse("{\"schema\": 1, \"titles\": 3}").by_title.empty());
    const Covers c = game_covers::parse(
        "{\"titles\": {\"xyz\": {\"picture\": \"a\"}, \"0100000000010000\": \"b\", \"050537E2542E2000\": {\"picture\": 4},"
        " \"0505A1B2C3D4E000\": {\"picture\": \"c\", \"x\": 900, \"original\": 5}}}");
    CHECK(c.by_title.size() == 1 && c.by_title.at(BOX2).x == 100 && c.by_title.at(BOX2).original.empty());
}

static void test_schema()
{
    Covers newer = game_covers::parse("{\"schema\": 2, \"titles\": {\"0100000000010000\": {\"picture\": \"a\"}}}");
    CHECK(newer.newer && newer.by_title.empty());
    CHECK(!game_covers::set(newer, KART, { "sdmc:/a.png", 50, "" }) && !game_covers::clear(newer, KART));
    // The keys this version does not know: the file's and a title's.
    Covers c = game_covers::parse(
        "{\"schema\": 1, \"later\": [1], \"titles\": {\"0100000000010000\": {\"picture\": \"a\", \"frame\": \"gold\"}}}");
    CHECK(game_covers::set(c, KART, { "sdmc:/b.png", 25, "" }));
    const std::string text = game_covers::text(c);
    CHECK(text.find("\"later\"") != std::string::npos && text.find("\"gold\"") != std::string::npos);
}

static void test_copy()
{
    const TempDir dir("game_covers");
    const std::string path = game_covers::copy_path(dir.path(), KART);
    CHECK(path == dir.path() + "/covers/0100000000010000.jpg");
    CHECK(game_covers::read_copy(path).empty());   // not there
    CHECK(paths::ensure_dir(dir.path() + "/covers"));
    CHECK(paths::atomic_write(path, ""));
    CHECK(game_covers::read_copy(path).empty());
    CHECK(paths::atomic_write(path, "jpeg"));
    CHECK(game_covers::read_copy(path).size() == 4);
    CHECK(paths::atomic_write(path, std::string(game_covers::COPY_MAX_BYTES + 1, 'x')));
    CHECK(game_covers::read_copy(path).empty());   // none of PlayGuard's
}

int main()
{
    test_round_trip();
    test_find();
    test_bad_input();
    test_schema();
    test_copy();
    return CHECK_DONE("game_covers tests passed");
}
