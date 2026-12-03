#include "HashTableChaining.h"
#include "HashFunctions.h"
#include <iostream>
#include <iomanip>
using namespace std;

HashTableChaining::HashTableChaining(int tableSize)
{
    table.resize(tableSize);        // tableSize empty chains
    count = 0;
}

// ============================ Q2 ============================
bool HashTableChaining::insert(int key)
{
    int slot = key % table.size();  // hash function: key % tableSize
    // Check if key already in chain
    for (int k : table[slot]) {
        if (k == key) {
            return false;  // already stored
        }
    }
    table[slot].push_back(key);
    count++;
    return true;
}

bool HashTableChaining::search(int key) const
{
    int slot = key % table.size();  // hash function
    for (int k : table[slot]) {
        if (k == key) {
            return true;
        }
    }
    return false;
}

int HashTableChaining::longestChain() const
{
    int maxChain = 0;
    for (int i = 0; i < (int)table.size(); i++) {
        int chainSize = (int)table[i].size();
        if (chainSize > maxChain) {
            maxChain = chainSize;
        }
    }
    return maxChain;
}

// ============================ Q7 ============================
bool HashTableChaining::remove(int key)
{
    int slot = key % table.size();  // hash function
    auto& chain = table[slot];
    for (auto it = chain.begin(); it != chain.end(); ++it) {
        if (*it == key) {
            chain.erase(it);
            count--;
            return true;
        }
    }
    return false;  // not found
}

// ============================ given ============================
int HashTableChaining::size() const
{
    return (int)table.size();
}

int HashTableChaining::keyCount() const
{
    return count;
}

double HashTableChaining::loadFactor() const
{
    return (double)count / size();
}

void HashTableChaining::printTable() const
{
    for (int i = 0; i < size(); i++) {
        cout << setw(4) << i << ":";
        bool first = true;
        for (int k : table[i]) {
            cout << (first ? " " : " -> ") << k;
            first = false;
        }
        cout << endl;
    }
}