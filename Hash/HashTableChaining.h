#pragma once
#include <vector>
#include <list>

// Separate chaining: every slot holds a chain (a std::list) of all
// keys whose hash is that slot. A collision makes a chain longer.
class HashTableChaining
{
private:
    std::vector<std::list<int>> table;  // table[i] = the chain of slot i
    int count;                          // keys stored

public:
    HashTableChaining(int tableSize);

    bool insert(int key);           // Q2: at the end of its chain;
                                    //     false = already stored
    bool search(int key) const;     // Q2: looks at ONE chain only
    int  longestChain() const;      // Q2
    bool remove(int key);           // Q7: false = not found

    int    size() const;            // number of slots
    int    keyCount() const;        // number of keys
    double loadFactor() const;      // keys / slots
    void   printTable() const;      // one line per slot
};