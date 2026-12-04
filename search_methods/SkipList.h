#pragma once

#include <cstddef>
#include <forward_list>
#include <vector>

class SkipList {
public:
    static constexpr std::size_t NOT_FOUND = static_cast<std::size_t>(-1);

    SkipList() = default;
    explicit SkipList(const std::vector<int>& data);
    SkipList(const SkipList&) = delete;
    SkipList& operator=(const SkipList&) = delete;
    SkipList(SkipList&&) noexcept = default;
    SkipList& operator=(SkipList&&) noexcept = default;

    std::size_t search(int target) const;

private:
    static constexpr std::size_t maxLevel = 16;

    struct Item;
    using List = std::forward_list<Item>;

    struct Item {
        int value;
        std::size_t index;
        List::iterator down;
    };

    std::vector<List> levels;
};

std::size_t skip_list_search(const std::vector<int>& data, const int& target);
  