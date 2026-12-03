#pragma once
#include <vector>

// Week 8: the hash function turns a key into a slot number
// 0 ... tableSize-1. All keys in this lab are >= 0 (Q1 d).

int hashFunction(int key, int tableSize);           // Q1: key % size

// Q1: counts[i] = how many of the keys hash to slot i
std::vector<int> bucketCounts(const std::vector<int>& keys,
                              int tableSize);

void printBuckets(const std::vector<int>& counts);  // given