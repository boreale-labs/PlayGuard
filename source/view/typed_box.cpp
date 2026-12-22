// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "view/typed_box.hpp"

#include "util/klog.hpp"

namespace
{
using Mode = aurore::TypeAheadSpec::Mode;

// How the profile searches. The field GNOME shows is RecyclerFrame's own: here
// its letters go straight to the row, within a second of each other.
aurore::TypeAheadSpec spec()
{
    const aurore::TypeAheadSpec s = aurore::Application::getTypeAhead();
    if (s.mode == Mode::FIELD || s.mode == Mode::FILTER) return { .mode = Mode::PREFIX, .timeout = 1000 };
    return s;
}

int64_t now_ms() { return aurore::getCPUTimeUsec() / 1000; }
}   // namespace

bool TypedBox::takesTyping()
{
    return this->rows && spec().mode != Mode::NONE && !this->rows().empty();
}

bool TypedBox::isTyping()
{
    return this->search.isActive(spec(), now_ms());
}

bool TypedBox::typed(const std::string& character)
{
    if (!this->rows) return false;
    const std::vector<Row> all = this->rows();
    const aurore::View* focus = aurore::Application::getCurrentFocus();
    int current = -1;
    for (size_t i = 0; i < all.size(); i++)
        if (all[i].view == focus) current = (int)i;
    const int to = this->search.type(spec(), character, now_ms(), (int)all.size(), current,
                                     [&all](int i) { return all[(size_t)i].text; });
    klog::debug("view", "typed in a list: row {} of {}", to, all.size());
    if (to < 0) return false;
    aurore::Application::giveFocus(all[(size_t)to].view);
    return true;
}
