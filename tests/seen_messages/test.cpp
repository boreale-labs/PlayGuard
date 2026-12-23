// Host tests for source/util/seen_messages.cpp: what was seen kept only while
// the account agreed, the file read as absent, of a newer version or with keys
// not known, and gone with its server.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "check.h"
#include "temp_dir.hpp"

#include <string>

#include "util/json_util.hpp"
#include "util/paths.hpp"
#include "util/seen_messages.hpp"

using namespace seen_messages;

namespace
{
void put(const std::string& text)
{
    std::string why;
    REQUIRE(paths::ensure_dir(paths::data_dir()) && paths::atomic_write(file(), text, &why));
}

std::string kept_text()
{
    std::string text;
    paths::read_file(file(), text);
    return text;
}

void test_rules()
{
    Kept k;
    CHECK(!saw(k, "m_1") && k.ids.empty());   // seen before the agreement: never said
    CHECK(agree(k, true) && !agree(k, true));
    CHECK(saw(k, "m_1") && saw(k, "m_2") && !saw(k, "m_1") && !saw(k, "") && k.ids.size() == 2);
    CHECK(said(k, { "m_1", "m_9" }) && !said(k, { "m_1" }) && k.ids == std::vector<std::string>{ "m_2" });
    CHECK(agree(k, false) && k.ids.empty());   // taken back: erased
    CHECK(agree(k, true) && k.ids.empty());
    for (size_t i = 0; i < MAX_KEPT + 5; i++) (void)saw(k, "n_" + std::to_string(i));
    CHECK(k.ids.size() == MAX_KEPT && k.ids.front() == "n_5");
}

void test_file()
{
    std::string why;
    CHECK(load("u-1") == (Kept{ "u-1", false, {} }));   // absent
    CHECK(save({ "u-1", true, { "m_1", "m_2" } }, &why));
    CHECK(load("u-1") == (Kept{ "u-1", true, { "m_1", "m_2" } }));
    CHECK(load("u-2") == (Kept{ "u-2", false, {} }));   // another server's

    // A key not known stays.
    put(R"({"schema":1,"server":"u-1","agreed":true,"ids":["m_1",7,"m_1"],"later":{"a":1}})");
    Kept k = load("u-1");
    CHECK(k.ids == std::vector<std::string>{ "m_1" });
    CHECK(save(k, &why) && nlohmann::json::parse(kept_text())["later"]["a"] == 1);

    // Ids without the agreement, or that is no yes: not to be said.
    put(R"({"schema":1,"server":"u-1","agreed":false,"ids":["m_1"]})");
    CHECK(load("u-1").ids.empty());
    put(R"({"schema":1,"server":"u-1","agreed":"yes","ids":["m_1"]})");
    CHECK(load("u-1") == (Kept{ "u-1", false, {} }));

    // A newer version's: as absent, and never written over nor removed.
    const std::string newer = R"({"schema":2,"server":"u-1","agreed":true,"ids":["m_1"]})";
    put(newer);
    CHECK(load("u-1") == (Kept{ "u-1", false, {} }));
    CHECK(!save({ "u-1", true, {} }, &why) && !why.empty());
    forget();
    CHECK(kept_text() == newer);

    put("not json");
    CHECK(load("u-1") == (Kept{ "u-1", false, {} }) && save({ "u-1", true, {} }, &why));
    forget();
    CHECK(!paths::exists_or_pending(file()));
    forget();   // nothing there
}
}   // namespace

int main()
{
    TempDir dir("seen_messages", TempDir::Enter);
    test_rules();
    test_file();
    CHECK_DONE("seen_messages");
}
