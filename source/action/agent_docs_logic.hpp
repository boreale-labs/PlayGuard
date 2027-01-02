// agent_docs_logic — the play documents (names, week, games) the agent has not
// taken yet. PlayGuard builds each one only when its text changes, so one the
// agent could not take is kept and handed over again at the next tick.
// Plain C++ so the host tests can run it (tests/agent_docs_logic).
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string>

namespace agent_docs_logic
{

class Waiting
{
  public:
    // The agent's answer to one document. It may end the session, and so call
    // clear() from inside flush().
    using Push = std::function<uint32_t(const std::string& name, const std::string& doc)>;

    // `doc` replaces the one still waiting under this name: only the newest counts.
    void put(const std::string& name, const std::string& doc);
    // Hands over what waits. A failure that can pass keeps the document and
    // stops there; what the agent refuses for good is forgotten.
    void flush(const Push& push);
    void clear();
    size_t size() const { return this->docs.size(); }

  private:
    std::map<std::string, std::string> docs;
};

}   // namespace agent_docs_logic
