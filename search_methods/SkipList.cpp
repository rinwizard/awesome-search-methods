#include "SkipList.h"
#include "Participants.h"
#include <map>
#include <iostream>

SkipList::Node::Node(int value, std::size_t index, int level)
    : value(value),
    index(index),
    next(level, nullptr)
{
}

SkipList::SkipList()
    : head(std::make_unique<Node>(0, 0, maxlevel)),
    generator(std::random_device{}()),
    coin(0, 1)
{
}

SkipList::SkipList(const std::vector<int>& data)
    : SkipList()
{
    nodes.reserve(data.size());

    for (std::size_t i = 0; i < data.size(); ++i)
    {
        insert(data[i], i);
    }
}

int SkipList::randomLevel()
{
    int level = 1;

    while (level < maxlevel && coin(generator) == 1)
    {
        ++level;
    }

    return level;
}

void SkipList::insert(int value, std::size_t index)
{
    std::array<Node*, maxlevel> update{};
    Node* current = head.get();

    for (int i = maxlevel - 1; i >= 0; --i)
    {
        while (current->next[i] != nullptr &&
            current->next[i]->value < value)
        {
            current = current->next[i];
        }

        update[i] = current;
    }

    int level = randomLevel();

    // Сначала создаём узел и отдаём владение вектору nodes.
    // Если что-то бросит исключение здесь, список ещё не тронут.
    auto owned = std::make_unique<Node>(value, index, level);
    Node* newNode = owned.get();
    nodes.push_back(std::move(owned));

    // Перелинковка: дальше исключений нет
    for (int i = 0; i < level; ++i)
    {
        newNode->next[i] = update[i]->next[i];
        update[i]->next[i] = newNode;
    }
}

std::size_t SkipList::search(int target) const
{
    const Node* current = head.get();

    for (int i = maxlevel - 1; i >= 0; --i)
    {
        while (current->next[i] != nullptr &&
            current->next[i]->value < target)
        {
            current = current->next[i];
        }
    }

    current = current->next[0];

    if (current != nullptr && current->value == target)
    {
        return current->index;
    }

    return NOT_FOUND;
}

std::size_t skip_list_search(const std::vector<int>& data, const int& target)
{
    static std::map<std::vector<int>, SkipList> cache;

    auto it = cache.find(data);

    if (it == cache.end())
    {
        // Строим список целиком до помещения в кэш:
        // при исключении в кэше не останется неполной записи.
        it = cache.emplace(data, SkipList(data)).first;
    }

    return it->second.search(target);
}
