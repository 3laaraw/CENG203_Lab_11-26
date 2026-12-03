#include "HashTableOpen.h"
#include "HashFunctions.h"
#include <iostream>
#include <iomanip>
using namespace std;

HashTableOpen::HashTableOpen(int tableSize, Mode probeMode, int r)
{
    table.assign(tableSize, EMPTY_SLOT);    // every slot starts empty
    mode = probeMode;
    R = r;
    count = 0;
}

int HashTableOpen::hash1(int key) const
{
    return hashFunction(key, size());       // Q1's function
}

// ============================ Q3 ============================
int HashTableOpen::probeIndex(int key, int i) const
{
    int h = hash1(key);
    switch (mode) {
    case LINEAR:                            // Q3
        return (h + i) % size();            // linear probing: (h + i) % size()
    case QUADRATIC:                         // Q4
        return (h + i * i) % size();        // quadratic probing: (h + i^2) % size()
    case DOUBLE_HASH:                       // Q5
        return (h + i * hash2(key)) % size(); // double hashing: (h + i * hash2(key)) % size()
    }
    return h;                               // never reached
}

// ============================ Q5 ============================
int HashTableOpen::hash2(int key) const
{
    return R - key % R;                      // step size: R - key % R
}

// ============================ Q3 ============================
bool HashTableOpen::insert(int key, int& probes)
{
    probes = 0;
    int size = this->size();
    
    // Probe loop: try successive probes
    for (int i = 0; i < size; i++) {
        int index = probeIndex(key, i);
        probes++;  // count this probe
        
        int value = table[index];
        if (value == EMPTY_SLOT || value == DELETED_SLOT) {
            // Found an empty or deleted slot - insert here
            table[index] = key;
            count++;
            return true;
        } else if (value == key) {
            // Key already exists
            return false;
        }
        // Otherwise, collision - continue probing
    }
    
    // Table is full
    return false;
}

// ============================ Q3 ============================
bool HashTableOpen::search(int key, int& probes) const
{
    probes = 0;
    int size = this->size();
    
    // Find the home slot first
    int h = hash1(key);
    
    // Probe loop
    for (int i = 0; i < size; i++) {
        int index = probeIndex(key, i);
        probes++;
        
        int value = table[index];
        if (value == EMPTY_SLOT) {
            // Reached an empty slot - key not found
            return false;
        } else if (value == key) {
            // Key found
            return true;
        }
        // Otherwise, collision - continue probing
    }
    
    // Table fully probed without finding key
    return false;
}

// ============================ Q7 ============================
bool HashTableOpen::remove(int key)
{
    int probes = 0;
    int size = this->size();
    int h = hash1(key);
    
    // Find the key using probe sequence
    for (int i = 0; i < size; i++) {
        int index = probeIndex(key, i);
        probes++;
        
        int value = table[index];
        if (value == EMPTY_SLOT) {
            // Reached an empty slot - key not found
            return false;
        } else if (value == key) {
            // Found the key - replace with tombstone
            table[index] = DELETED_SLOT;
            count--;
            return true;
        }
    }
    
    return false;  // Key not found
}

// ============================ given ============================
int HashTableOpen::size() const
{
    return (int)table.size();
}

int HashTableOpen::keyCount() const
{
    return count;
}

double HashTableOpen::loadFactor() const
{
    return (double)count / size();
}

void HashTableOpen::printTable() const
{
    cout << "  slot:";
    for (int i = 0; i < size(); i++)
        cout << setw(4) << i;
    cout << endl << "  key :";
    for (int value : table) {
        if (value == EMPTY_SLOT)
            cout << "   .";
        else if (value == DELETED_SLOT)
            cout << "   X";
        else
            cout << setw(4) << value;
    }
    cout << endl;
}

void HashTableOpen::printProbeSequence(int key) const
{
    vector<bool> seen(size(), false);
    int distinct = 0;
    for (int i = 0; i < size(); i++) {
        int index = probeIndex(key, i);
        cout << index << " ";
        if (!seen[index]) {
            seen[index] = true;
            distinct++;
        }
    }
    cout << "  distinct slots = " << distinct;
}