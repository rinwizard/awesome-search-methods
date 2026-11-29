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
    : head(new Node(0, 0, maxlevel)),
    generator(std::random_device{}()),
    coin(0, 1)
{
}

SkipList::SkipList(const std::vector<int>& data)
    : SkipList()
{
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
    std::vector<Node*> update(maxlevel);
    Node* current = head;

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

    Node* newNode = new Node(value, index, level);

    for (int i = 0; i < level; ++i)
    {
        newNode->next[i] = update[i]->next[i];
        update[i]->next[i] = newNode;
    }

    nodes.emplace_back(newNode);
}

std::size_t SkipList::search(int target) const
{
    Node* current = head;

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
        auto result = cache.try_emplace(data);
        it = result.first;

        for (std::size_t i = 0; i < data.size(); ++i)
        {
            it->second.insert(data[i], i);
        }
    }

    return it->second.search(target);
}