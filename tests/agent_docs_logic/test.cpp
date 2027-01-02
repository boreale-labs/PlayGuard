// Host tests for source/action/agent_docs_logic.cpp: a play document the agent
// could not take is handed over again.
#include "check.h"

#include <string>
#include <vector>

#include "action/agent_docs_logic.hpp"
#include "sync/agent_ipc.h"

using agent_docs_logic::Waiting;

int main()
{
    std::vector<std::string> taken;
    uint32_t answer = 0;
    int calls = 0;
    const Waiting::Push push = [&](const std::string& name, const std::string& doc) {
        calls++;
        if (answer == 0) taken.push_back(name + "=" + doc);
        return answer;
    };

    // Taken at once: nothing waits, and nothing is sent twice.
    Waiting w;
    w.put("week", "1");
    w.flush(push);
    w.flush(push);
    CHECK(taken == std::vector<std::string>{ "week=1" });
    CHECK(w.size() == 0);

    // A call that failed (0xF601), then the agent answers: the week goes out,
    // without PlayGuard building it again.
    taken.clear();
    answer = 0xF601;
    w.put("week", "2");
    w.flush(push);
    CHECK(taken.empty());
    answer = 0;
    w.flush(push);
    CHECK(taken == std::vector<std::string>{ "week=2" });
    CHECK(w.size() == 0);

    // While it waits, a newer one takes its place.
    taken.clear();
    answer = AGENT_RC_PROTOCOL;
    w.put("week", "3");
    w.flush(push);
    w.put("week", "4");
    answer = 0;
    w.flush(push);
    CHECK(taken == std::vector<std::string>{ "week=4" });

    // One failure stops the round: the others wait for the next one.
    taken.clear();
    answer = 0xF601;
    calls = 0;
    w.put("games", "g");
    w.put("names", "n");
    w.flush(push);
    CHECK(calls == 1);
    answer = 0;
    w.flush(push);
    CHECK(taken.size() == 2);

    // Refused for good: forgotten, and the others still go.
    taken.clear();
    w.put("games", "too large");
    w.put("week", "5");
    w.flush([&](const std::string& name, const std::string& doc) -> uint32_t {
        if (name == "games") return AGENT_RC_TOO_LARGE;
        taken.push_back(name + "=" + doc);
        return 0;
    });
    CHECK(taken == std::vector<std::string>{ "week=5" });
    CHECK(w.size() == 0);

    // The session ends during the call: the list goes with it.
    w.put("names", "n");
    w.put("week", "6");
    w.flush([&](const std::string&, const std::string&) -> uint32_t {
        w.clear();
        return AGENT_RC_NO_SESSION;
    });
    CHECK(w.size() == 0);
    return CHECK_DONE("agent_docs_logic tests passed");
}
