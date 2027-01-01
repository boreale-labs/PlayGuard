// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/agent_docs_logic.hpp"

#include "action/agent_finals_logic.hpp"

namespace agent_docs_logic
{

void Waiting::put(const std::string& name, const std::string& doc)
{
    this->docs[name] = doc;
}

void Waiting::flush(const Push& push)
{
    while (!this->docs.empty()) {
        const std::string name = this->docs.begin()->first;
        const std::string doc = this->docs.begin()->second;
        if (agent_finals_logic::after_push(push(name, doc)) == agent_finals_logic::Next::Wait) return;
        this->docs.erase(name);   // by name: the call may have emptied the list
    }
}

void Waiting::clear()
{
    this->docs.clear();
}

}   // namespace agent_docs_logic
