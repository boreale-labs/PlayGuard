// Host tests for source/util/account_totals.cpp: kept and given back while the
// game's total holds, dropped with another list of accounts, unknown keys
// kept, a newer schema never written over.
#include "check.h"
#include "fs.hpp"
#include "temp_dir.hpp"

#include "util/account_totals.hpp"
#include "util/paths.hpp"

using account_totals::Share;
using account_totals::Stamp;
using account_totals::Store;

static const std::string GAME = "0100abcd00010000";
static const Stamp STAMP = { 900, 12, 1700000000 };

static void test_kept(const std::string& file)
{
    {
        Store s(file, "a=Lou\nb=Zoe");
        CHECK(!s.get(GAME, STAMP));
        s.put(GAME, STAMP, { { "Lou", 600, 8 }, { "Zoe", 300, 4 } });
        CHECK(s.save());
    }
    const Store s(file, "a=Lou\nb=Zoe");
    const auto got = s.get(GAME, STAMP);
    CHECK(got && got->size() == 2 && (*got)[1].nickname == "Zoe" && (*got)[1].seconds == 300 && (*got)[1].launches == 4);
    // Played since: asked again.
    CHECK(!s.get(GAME, { 960, 13, 1700000100 }) && !s.get(GAME, { 900, 13, 1700000000 }) && !s.get(GAME, { 900, 12, 1700000001 }));
    // An account added, removed or renamed: nothing holds.
    CHECK(!Store(file, "a=Lou").get(GAME, STAMP) && !Store(file, "a=Lou\nb=Max").get(GAME, STAMP));
    CHECK(!Store(file, "").get(GAME, STAMP));
}

static void test_unknown_and_newer(const std::string& file)
{
    std::string text;
    CHECK(paths::atomic_write(file, R"({"schema":1,"accounts":"a=Lou","later":7,"games":{}})"));
    {
        Store s(file, "a=Lou");
        s.put(GAME, STAMP, {});
        CHECK(s.save() && paths::read_file(file, text) && text.find("\"later\":7") != std::string::npos);
        CHECK(Store(file, "a=Lou").get(GAME, STAMP));   // no account has any: still an answer
    }
    const std::string newer = R"({"schema":2,"accounts":"a=Lou","games":{}})";
    CHECK(paths::atomic_write(file, newer));
    Store s(file, "a=Lou");
    s.put(GAME, STAMP, {});
    CHECK(!s.get(GAME, STAMP) && s.save() && paths::read_file(file, text) && text == newer);
    CHECK(paths::atomic_write(file, "cut sho"));
    Store damaged(file, "a=Lou");
    damaged.put(GAME, STAMP, {});
    CHECK(damaged.save() && Store(file, "a=Lou").get(GAME, STAMP));
}

int main()
{
    const TempDir dir("account_totals");
    test_kept(dir.path() + "/cache/account_totals.json");
    test_unknown_and_newer(dir.path() + "/cache/account_totals.json");
    return CHECK_DONE("account_totals: all tests passed");
}
