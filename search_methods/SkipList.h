#pragma once

#include <vector>
#include <cstddef>
#include <random>
#include <memory>

class SkipList {
private:
    int maxlevel = 16;

    struct Node {
        int value;
        std::size_t index;
        std::vector<Node*> next;

        Node(int value, std::size_t index, int level);
    };

    Node* head;

    std::vector<std::unique_ptr<Node>> nodes;

    std::mt19937 generator;
    std::uniform_int_distribution<int> coin;

    int randomLevel();

public:
    SkipList();

    explicit SkipList(const std::vector<int>& data);

    void insert(int value, std::size_t index);

    std::size_t search(int target) const;
};

std::size_t skip_list_search(const std::vector<int>& data, const int& target);