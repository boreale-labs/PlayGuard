// Host tests for source/action/sidebar_logic.cpp: which tabs can be hidden,
// the list kept in order and without strangers, the start tab when it is
// hidden, and the separators left with nothing after them.
#include "check.h"

#include "action/sidebar_logic.hpp"

using namespace sidebar_logic;
using V = std::vector<std::string>;

int main()
{
    CHECK(hideable("console") && hideable("about") && hideable("play_timer"));
    CHECK(!hideable("dashboard") && !hideable("preferences"));   // where it opens, where it comes back
    CHECK(!hideable("") && !hideable("clock") && !hideable("Console"));

    // Hidden or shown again, in the sidebar's order, once each.
    V h = set_hidden({}, "history", true);
    h = set_hidden(h, "activity", true);
    h = set_hidden(h, "history", true);
    CHECK(h == V({ "activity", "history" }));
    CHECK(is_hidden(h, "activity") && !is_hidden(h, "console"));
    CHECK(set_hidden(h, "activity", false) == V({ "history" }));
    CHECK(set_hidden(h, "activity", false) == set_hidden(set_hidden(h, "activity", false), "activity", false));
    // Today and Preferences can never be hidden, nor an unknown tab.
    CHECK(set_hidden(h, "dashboard", true) == h);
    CHECK(set_hidden(h, "preferences", true) == h);
    CHECK(set_hidden(h, "nowhere", true) == h);
    // A list from a file with strangers and a different order comes out clean.
    CHECK(set_hidden({ "about", "dashboard", "console", "console", "x" }, "history", false) == V({ "console", "about" }));

    // Starting on a hidden tab starts on Today.
    CHECK(start_tab("console", { "console" }) == "dashboard");
    CHECK(start_tab("console", { "about" }) == "console");
    CHECK(start_tab("preferences", { "preferences" }) == "preferences");
    CHECK(start_tab("dashboard", {}) == "dashboard");

    // PlayGuard's sidebar: Today | five tabs | Console, Boréale | Preferences, About.
    auto tab = [](bool shown) { return Entry{ false, shown }; };
    const Entry sep{ true, true };
    std::vector<Entry> all = { tab(true), sep, tab(true), tab(true), tab(true), tab(true), tab(true), sep, tab(true), tab(true), sep, tab(true), tab(true) };
    CHECK(layout(all) == std::vector<bool>(13, true));

    // Console and Boréale hidden: their separator goes with them.
    auto some = all;
    some[8].shown = false;
    some[9].shown = false;
    auto out = layout(some);
    CHECK(!out[7] && out[10] && !out[8] && !out[9] && out[6]);

    // The five hidden: the separator above them goes, not the next.
    some = all;
    for (int i = 2; i <= 6; i++) some[i].shown = false;
    out = layout(some);
    CHECK(!out[1] && out[7] && out[10]);

    // About hidden: Preferences keeps its separator; nothing but Today and Preferences left.
    some = all;
    for (int i : { 2, 3, 4, 5, 6, 8, 9, 12 }) some[i].shown = false;
    out = layout(some);
    CHECK(!out[1] && !out[7] && out[10] && out[0] && out[11] && !out[12]);

    // Nothing at all above a separator: it is not shown first.
    CHECK(layout({ sep, tab(true) }) == std::vector<bool>({ false, true }));
    CHECK(layout({}).empty());
    return CHECK_DONE("sidebar_logic tests passed");
}
