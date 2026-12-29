// Host tests for source/action/server_in_use.cpp: which server of the shared
// list PlayGuard talks to, and the file that keeps it.
#include "check.h"
#include "temp_dir.hpp"

#include "action/server_in_use.hpp"
#include "util/paths.hpp"

using lantern_kit::Server;

namespace
{
Server server(const char* id, const char* uid)
{
    Server s;
    s.id      = id;
    s.uid     = uid;
    s.lan_url = std::string("https://") + id + ".example.org";
    return s;
}

void test_pick()
{
    const std::vector<Server> all = { server("a", ""), server("b", "B"), server("c", "C") };
    CHECK(!server_in_use::pick({}, "B", "C"));
    CHECK(server_in_use::pick(all, "C", "B")->id == "c");    // the one kept
    CHECK(server_in_use::pick(all, "gone", "C")->id == "c"); // else where the backups go
    CHECK(server_in_use::pick(all, "", "")->id == "b");      // else the first signed in to
    CHECK(server_in_use::pick({ all[0] }, "", "")->id == "a");
}

void test_file()
{
    CHECK(server_in_use::load().empty());
    std::string why;
    CHECK(server_in_use::save("B", &why) && server_in_use::load() == "B");
    CHECK(paths::atomic_write(server_in_use::file(), R"({"schema":1,"server":"B","later":3})"));
    std::string text;
    CHECK(server_in_use::save("C", &why) && paths::read_file(server_in_use::file(), text));
    CHECK(text.find("\"later\"") != std::string::npos);   // an unknown key is kept
    const std::string newer = R"({"schema":2,"server":"Z"})";
    CHECK(paths::atomic_write(server_in_use::file(), newer));
    CHECK(server_in_use::load().empty() && !server_in_use::save("B", &why));
    CHECK(paths::read_file(server_in_use::file(), text) && text == newer);
}

void test_keep_own()
{
    std::remove(server_in_use::file().c_str());
    const std::string own = paths::data_dir() + "/servers.json";
    CHECK(paths::atomic_write(own, lantern_kit::servers_to_json({ server("b", "B") })));
    server_in_use::keep_own();
    CHECK(server_in_use::load() == "B");
    CHECK(paths::atomic_write(own, lantern_kit::servers_to_json({ server("c", "C") })));
    server_in_use::keep_own();   // one is kept already
    CHECK(server_in_use::load() == "B");
}
}   // namespace

int main()
{
    TempDir tmp("server_in_use", TempDir::Enter);
    CHECK(paths::ensure_dir(paths::data_dir()));
    test_pick();
    test_file();
    test_keep_own();
    CHECK(tmp.remove());
    return CHECK_DONE("server_in_use: all passed");
}
