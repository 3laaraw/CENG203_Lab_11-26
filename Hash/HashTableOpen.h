#pragma once
#include <vector>

const int EMPTY_SLOT = -1;          // a slot that was never used
const int DELETED_SLOT = -2;        // a removed key: a tombstone (Q7)

// Open addressing: the keys are stored in the table itself. When the
// home slot is taken, the key tries other slots - its PROBE SEQUENCE.
// Linear, quadratic and double hashing differ only in probeIndex().
class HashTableOpen
{
public:
    enum Mode { LINEAR, QUADRATIC, DOUBLE_HASH };

private:
    std::vector<int> table;         // a key, EMPTY_SLOT or DELETED_SLOT
    Mode mode;
    int  R;                         // the prime of hash2 (Q5)
    int  count;                     // keys stored

public:
    HashTableOpen(int tableSize, Mode probeMode, int r = 7);

    int  hash1(int key) const;              // the home slot
    int  hash2(int key) const;              // Q5: the step, 1 ... R
    int  probeIndex(int key, int i) const;  // Q3-Q5: slot of probe i

    bool insert(int key, int& probes);      // Q3: false = already
                                            // stored or no free slot
    bool search(int key, int& probes) const;    // Q3
    bool remove(int key);                   // Q7: leaves a tombstone

    int    size() const;                    // number of slots
    int    keyCount() const;
    double loadFactor() const;
    void   printTable() const;
    void   printProbeSequence(int key) const;   // Q4, Q5
};