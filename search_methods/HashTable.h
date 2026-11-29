#pragma once
#include <vector>
#include <cstddef>
#include <utility>

struct HashTable {
	std::vector<std::vector<std::pair<int, std::size_t>>> buckets;
	int tableSize;

	HashTable(int requestedSize);
	int getHash(int key);
	void insert(int key, std::size_t index);
	std::size_t getIndex(int key);
};

std::size_t hash_search(const std::vector<int>& data, const int& target);