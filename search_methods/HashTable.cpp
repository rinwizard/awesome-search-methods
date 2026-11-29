#include "HashTable.h"
#include "Participants.h"

static bool isPrime(int n) {
	if (n <= 1) return false;
	if (n == 2) return true;
	if (n % 2 == 0) return false;
	for (int i = 3; i * i <= n; i += 2) {
		if (n % i == 0) return false;
	}
	return true;
}

static int findNextPrime(int n) {
	while (true) {
		if (isPrime(n)) return n;
		n++;
	}
}

HashTable::HashTable(int requestedSize) {
	tableSize = findNextPrime(requestedSize);
	buckets.resize(tableSize);
	for (int i = 0; i < tableSize; i++) {
		buckets[i].reserve(3);
	}
}

int HashTable::getHash(int key) {
	int safeKey = (key < 0) ? -key : key;
	return safeKey % tableSize;
}

void HashTable::insert(int key, std::size_t index) {
	int hashIndex = getHash(key);
	buckets[hashIndex].push_back({ key, index });
}

std::size_t HashTable::getIndex(int key) {
	int hashIndex = getHash(key);
	for (std::size_t i = 0; i < buckets[hashIndex].size(); i++) {
		if (buckets[hashIndex][i].first == key) {
			return buckets[hashIndex][i].second;
		}
	}
	return NOT_FOUND;
}

std::size_t hash_search(const std::vector<int>& data, const int& target) {
	if (data.empty()) return NOT_FOUND;

	int size = data.size() * 1.5;
	HashTable table(size);

	for (std::size_t i = 0; i < data.size(); i++) {
		table.insert(data[i], i);
	}

	return table.getIndex(target);
}