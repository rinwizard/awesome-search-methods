#include "SkipList.h"

#include <algorithm>
#include <iterator>
#include <map>
#include <random>
#include <utility>


SkipList::SkipList(const std::vector<int>& data)
{
    std::vector<std::pair<int, std::size_t>> sorted;
    sorted.reserve(data.size());
    for (std::size_t i = 0; i < data.size(); ++i)
    {
        sorted.emplace_back(data[i], i);
    }
    std::sort(sorted.begin(), sorted.end()); 

    levels.reserve(maxLevel);
    levels.emplace_back();

    auto tail = levels[0].before_begin();
    for (const auto& [value, index] : sorted)
    {
        tail = levels[0].emplace_after(tail, Item{ value, index, List::iterator{} });
    }

    std::mt19937 generator{ std::random_device{}() };
    std::bernoulli_distribution coin(0.5);

    while (levels.size() < maxLevel)
    {
        List upper;
        auto t = upper.before_begin();

        List& lower = levels.back();
        for (auto it = lower.begin(); it != lower.end(); ++it)
        {
            if (coin(generator))
            {
                t = upper.emplace_after(t, Item{ it->value, it->index, it });
            }
        }

        if (upper.empty())
        {
            break;
        }
        levels.push_back(std::move(upper));
    }
}

std::size_t SkipList::search(int target) const
{
    using ConstIt = List::const_iterator;

    ConstIt pos;
    bool havePos = false;

    for (std::size_t l = levels.size(); l-- > 0;)
    {
        const List& list = levels[l];
        ConstIt it = havePos ? pos : list.cbefore_begin();

        while (true)
        {
            ConstIt next = std::next(it);
            if (next == list.cend() || next->value >= target)
            {
                break;
            }
            it = next;
        }

        if (l == 0)
        {
            ConstIt next = std::next(it);
            if (next != list.cend() && next->value == target)
            {
                return next->index;
            }
            return NOT_FOUND;
        }

        if (it == list.cbefore_begin())
        {
            havePos = false;
        }
        else
        {
            pos = it->down;
            havePos = true;
        }
    }

    return NOT_FOUND;
}

std::size_t skip_list_search(const std::vector<int>& data, const int& target)
{
    static std::map<std::vector<int>, SkipList> cache;

    auto it = cache.find(data);
    if (it == cache.end())
    {
        it = cache.emplace(data, SkipList(data)).first;
    }

    return it->second.search(target);
}
