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

void test_takes_over()
{
    const std::vector<Server> all = { server("a", "A"), server("b", "B") };
    CHECK(server_in_use::takes_over(all, "", "B"));      // none kept yet
    CHECK(server_in_use::takes_over(all, "B", "B"));     // the one in use
    CHECK(server_in_use::takes_over(all, "gone", "B"));  // the kept one is off the list
    CHECK(!server_in_use::takes_over(all, "A", "B"));    // another is in use: it stays
}

// The servers screen is the kit's from now on: what the version before kept is
// read as it is, a change from that screen keeps the rest, and the file of the
// accesses (the linked accounts, by uid) is left alone.
void test_kept_over_the_new_screen()
{
    const std::string kept = R"({"schema":2,"device":"Living room","servers":[)"
                             R"({"id":"a","uid":"A","name":"Home","lan_url":"https://a.example.org","later":1},)"
                             R"({"id":"b","uid":"B","name":"Office","wan_url":"https://b.example.org"}]})";
    const std::string accesses = R"({"schema":1,"servers":{"A":{"token":"sealed-a"},"B":{"token":"sealed-b"}}})";
    const std::string dir = lantern_kit::servers_file().substr(0, lantern_kit::servers_file().rfind('/'));
    const std::string lantern = dir + "/lantern.json";
    CHECK(paths::ensure_dir(dir));
    CHECK(paths::atomic_write(lantern_kit::servers_file(), kept) && paths::atomic_write(lantern, accesses));

    std::vector<Server> all = lantern_kit::load_servers();
    CHECK(all.size() == 2 && all[0].uid == "A" && all[1].uid == "B");
    CHECK(server_in_use::pick(all, "B", "")->name == "Office");
    all[0].name = "Attic";
    std::string why, text;
    CHECK(lantern_kit::save_servers(all, &why));
    all = lantern_kit::load_servers();
    CHECK(all.size() == 2 && all[0].name == "Attic" && all[0].uid == "A" && all[1].uid == "B");
    CHECK(paths::read_file(lantern_kit::servers_file(), text) && text.find("\"later\"") != std::string::npos);
    CHECK(text.find("Living room") != std::string::npos);
    CHECK(paths::read_file(lantern, text) && text == accesses);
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
    test_takes_over();
    test_kept_over_the_new_screen();
    CHECK(tmp.remove());
    return CHECK_DONE("server_in_use: all passed");
}
