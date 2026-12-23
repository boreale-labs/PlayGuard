// Host tests for source/util/look_back.cpp: Seasonal decor and Appearance put
// back as the keys of config.json earlier builds read, and taken over again
// by this one after that.
#include "check.h"
#include "temp_dir.hpp"

#include <string>

#include "util/look_back.hpp"
#include "util/look_extra.hpp"
#include "util/paths.hpp"

using nlohmann::json;

static void test_put()
{
    json c = json::parse(R"({"theme":"dark","look_extra":{"schema":1,"values":{"kit/festive":"off","kit/appearance":"native","kit/new":"x"}}})");
    CHECK(look_back::put(c) == 2);
    CHECK(c["festive"] == false && c["appearance"] == "native" && c["theme"] == "dark");
    // The rest of look_extra stays, for the version that knows it.
    CHECK(c["look_extra"]["values"] == json::parse(R"({"kit/new":"x"})"));
    CHECK(look_back::put(c) == 0 && c["festive"] == false);   // again: nothing left to move, the keys stay

    // This version back: what the earlier build says is taken over.
    c["appearance"] = "aurore";
    ui::Prefs look;
    look_extra::read(c, look);
    CHECK(!look_extra::festive(look) && look_extra::appearance(look) == "boreale");

    // One of the two chosen: the other said at its default.
    json one = json::parse(R"({"look_extra":{"schema":1,"values":{"kit/festive":"off"}}})");
    CHECK(look_back::put(one) == 1 && one["festive"] == false && one["appearance"] == "aurore");
}

static void test_left_alone()
{
    json none = json::parse(R"({"festive":false})");
    CHECK(look_back::put(none) == 0 && none == json::parse(R"({"festive":false})"));
    const json newer = json::parse(R"({"look_extra":{"schema":2,"values":{"kit/festive":"off"}}})");
    json c = newer;
    CHECK(look_back::put(c) == 0 && c == newer);
}

static void test_file()
{
    const std::string file = "config.json";
    CHECK(look_back::file(file, 1) == 0);   // none
    CHECK(paths::atomic_write(file, "{ broken"));
    CHECK(look_back::file(file, 1) == 0);
    const std::string newer = R"({"schema":2,"look_extra":{"schema":1,"values":{"kit/festive":"off"}}})";
    std::string text;
    CHECK(paths::atomic_write(file, newer) && look_back::file(file, 1) == 0 && paths::read_file(file, text) && text == newer);
    CHECK(paths::atomic_write(file, R"({"schema":1,"unknown":5,"look_extra":{"schema":1,"values":{"kit/festive":"off"}}})"));
    CHECK(look_back::file(file, 1) == 1);
    CHECK(paths::read_file(file, text));
    const json back = json::parse(text);
    CHECK(back["festive"] == false && back["unknown"] == 5);
}

int main()
{
    TempDir tmp("look_back", TempDir::Enter);
    test_put();
    test_left_alone();
    test_file();
    CHECK(tmp.remove());
    return CHECK_DONE("look_back assertions passed");
}
