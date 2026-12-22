// Host tests for source/util/carried_play.cpp: read, written and read back,
// unknown keys kept, a newer schema never written over, the same rows added
// twice, an import's taken away.
#include "check.h"
#include "fs.hpp"
#include "temp_dir.hpp"

#include "util/carried_play.hpp"

using carried_play::Carried;

static const char* GAME = "0100abcd00010000";

static void test_parse()
{
    CHECK(carried_play::parse("").rows.empty() && !carried_play::parse("").newer);
    CHECK(carried_play::parse("no json").rows.empty());
    const Carried none = carried_play::parse(R"({"schema":2,"rows":[{"title_id":"0100abcd00010000","seconds":5}]})");
    CHECK(none.newer && none.rows.empty());
    // No schema counts as 1; a row without an ID or a time is left out.
    Carried c = carried_play::parse(R"({"later":7,"rows":[{"title_id":"0100abcd00010000","name":"Star Racer","account":"Lou","seconds":5,"source":"import:a:b"},
        {"title_id":"x","seconds":5},{"title_id":"0100abcd00010000","seconds":-1},3]})");
    CHECK(c.rows.size() == 1 && c.rows[0].seconds == 5 && c.rows[0].account == "Lou");
    const std::string text = carried_play::text(c);
    CHECK(text.find("\"later\": 7") != std::string::npos && text.find("\"schema\": 1") != std::string::npos);
    CHECK(carried_play::parse(text).rows.size() == 1);
}

static void test_add_remove()
{
    Carried c;
    const std::vector<carried_play::Row> rows = { { GAME, "Star Racer", "", 100, "import:a:1" }, { GAME, "Star Racer", "Lou", 60, "import:a:1" },
                                                  { GAME, "Star Racer", "Zoe", 0, "import:a:1" } };
    CHECK(carried_play::add(c, rows) == 2);
    CHECK(carried_play::add(c, rows) == 0 && c.rows.size() == 2);
    const std::vector<carried_play::Row> again = { { GAME, "", "", 900, "import:b:2" } };
    CHECK(carried_play::add(c, again) == 0 && c.rows[0].seconds == 100);
    CHECK(carried_play::remove(c, "import:b:2") == 0);
    CHECK(carried_play::remove(c, "import:a:1") == 2 && c.rows.empty());
}

static void test_files()
{
    TempDir dir("carried");
    Carried c;
    const std::vector<carried_play::Row> rows = { { GAME, "Star Racer", "", 100, "import:a:1" } };
    carried_play::add(c, rows);
    CHECK(carried_play::save(dir.path() + "/emummc", c));
    CHECK(carried_play::load(dir.path() + "/emummc").rows.size() == 1);
    CHECK(carried_play::load(dir.path() + "/none").rows.empty());
    fs::write(carried_play::file(dir.path()), R"({"schema":9})");
    const Carried newer = carried_play::load(dir.path());
    std::string error;
    CHECK(newer.newer && !carried_play::save(dir.path(), newer, &error) && !error.empty());
    CHECK(fs::read(carried_play::file(dir.path())) == R"({"schema":9})");
}

int main()
{
    test_parse();
    test_add_remove();
    test_files();
    return CHECK_DONE("carried_play: all tests passed");
}
