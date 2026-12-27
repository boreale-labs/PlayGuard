// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#include "action/games_logic.hpp"

#include <algorithm>
#include <numeric>

namespace games_logic
{

int grid_neighbour(int index, int count, int columns, int dy)
{
    if (columns <= 0 || index < 0 || index >= count) return -1;
    const int row = index / columns + dy;
    const int rows = (count + columns - 1) / columns;
    if (row < 0 || row >= rows) return -1;
    return std::min(row * columns + index % columns, count - 1);
}

std::pair<size_t, size_t> icon_window(size_t focus, size_t count, size_t behind, size_t ahead)
{
    const size_t first = focus > behind ? focus - behind : 0;
    const size_t end = std::min(count, focus + ahead + 1);
    return { std::min(first, end), end };
}

Order order_of_word(std::string_view word)
{
    return word == ORDER_WORDS[1] ? Order::Recent : word == ORDER_WORDS[2] ? Order::Name : Order::Played;
}

Order next_order(Order order)
{
    return static_cast<Order>((static_cast<int>(order) + 1) % 3);
}

std::vector<size_t> ordered(const std::vector<Sortable>& games, Order order)
{
    std::vector<size_t> out(games.size());
    std::iota(out.begin(), out.end(), size_t{ 0 });
    if (order == Order::Recent)
        std::stable_sort(out.begin(), out.end(), [&games](size_t a, size_t b) { return games[a].last > games[b].last; });
    else if (order == Order::Name)
        std::stable_sort(out.begin(), out.end(), [&games](size_t a, size_t b) {
            if (games[a].name.empty() != games[b].name.empty()) return games[b].name.empty();
            return games[a].name < games[b].name;
        });
    return out;
}

}   // namespace games_logic
