// Host tests for util/atlas_covers.hpp: Atlas' list of covers as read, the
// address asked for a cover, what is kept, and the simulated answers.
#include "check.h"
#include <cstdlib>
#include <string>

#include "fs.hpp"
#include "temp_dir.hpp"
#include "util/atlas_covers.hpp"

using atlas_covers::Answer;
using atlas_covers::Book;

static constexpr uint64_t KART = 0x0100A1B2C3D40000ULL;

static void test_parse()
{
    const Book b = atlas_covers::parse(R"({"schema": 1, "platform": "switch", "generated": "2026-12-22", "source": "IGDB", "later": [1],
        "games": {"0100A1B2C3D40000": "co1abc", "0100A1B2C3D41000": "../../x", "0100A1B2C3D42000": "CO1ABC", "0100A1B2C3D43000": 7,
                  "0100A1B2C3D4": "co1abd", "zz00A1B2C3D44000": "co1abe", "0000000000000000": "co1abf"}})");
    CHECK(b.games.size() == 1 && b.day == "2026-12-22" && !b.newer);
    CHECK(atlas_covers::name_of(b, KART) == "co1abc" && atlas_covers::name_of(b, KART + 0x1000).empty());
}

static void test_refused()
{
    // Damaged, cut short, without a schema or its games: nothing, and no error.
    for (const char* bad : { "", "{", "[]", "null", R"({"games": {"0100A1B2C3D40000": "co1abc"}})", R"({"schema": 1})",
                             R"({"schema": 1, "games": ["co1abc"]})", R"({"schema": 1, "games": {"0100A1B2C3D40000": "co1)" }) {
        const Book b = atlas_covers::parse(bad);
        CHECK(b.games.empty() && !b.newer);
    }
    const Book later = atlas_covers::parse(R"({"schema": 2, "games": {"0100A1B2C3D40000": "co1abc"}})");
    CHECK(later.games.empty() && later.newer);
}

static void test_address()
{
    CHECK(atlas_covers::picture_url("co1abc") ==
          "https://wsrv.nl/?url=https%3A%2F%2Fimages.igdb.com%2Figdb%2Fimage%2Fupload%2Ft_cover_big%2Fco1abc.jpg&w=256&h=256&fit=cover&output=jpg&q=75");
    for (const char* bad : { "", "co1ab", "co1abc&x=1", "co1/abc", "Co1abc", "co1abcdefghijklmnopqrstuvwxyz0123456789abcd" }) {
        CHECK(!atlas_covers::plain_name(bad) && atlas_covers::picture_url(bad).empty());
        std::string body, why;
        CHECK(atlas_covers::fetch_picture(bad, &body, &why) == Answer::None);
    }
    CHECK(atlas_covers::picture_path("d", "co1abc") == "d/co1abc.jpg");
}

static void test_stale()
{
    CHECK(atlas_covers::stale(-1) && atlas_covers::stale(atlas_covers::BOOK_KEEP_S));
    CHECK(!atlas_covers::stale(0) && !atlas_covers::stale(atlas_covers::BOOK_KEEP_S - 1));
}

static void test_files()
{
    TempDir tmp("atlas_covers", TempDir::Enter);
    fs::write("sim/covers.json", "the list");
    fs::write("sim/co1abc.jpg", "a picture");
    fs::write("sim/co1big.jpg", std::string(atlas_covers::PICTURE_MAX_BYTES + 1, 'x'));
    fs::write("sim/co1nil.jpg", "");
    std::string body, why;
    unsetenv("PLAYGUARD_SIM_ATLAS");
    CHECK(atlas_covers::fetch_book(&body, &why) == Answer::Failed && !why.empty());
    setenv("PLAYGUARD_SIM_ATLAS", "sim", 1);
    CHECK(atlas_covers::fetch_book(&body, &why) == Answer::Ok && body == "the list");
    CHECK(atlas_covers::fetch_picture("co1abc", &body, &why) == Answer::Ok && body == "a picture");
    CHECK(atlas_covers::fetch_picture("co1big", &body, &why) == Answer::None);
    CHECK(atlas_covers::fetch_picture("co1zzz", &body, &why) == Answer::Failed);
    CHECK(atlas_covers::read_picture("sim/co1abc.jpg").size() == 9);
    for (const char* bad : { "", "sim/co1zzz.jpg", "sim/co1big.jpg", "sim/co1nil.jpg" }) CHECK(atlas_covers::read_picture(bad).empty());
    CHECK(tmp.remove());
}

int main()
{
    test_parse();
    test_refused();
    test_address();
    test_stale();
    test_files();
    return CHECK_DONE("atlas_covers: all tests passed");
}
