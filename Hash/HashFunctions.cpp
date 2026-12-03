#include "HashFunctions.h"
#include <iostream>
#include <iomanip>                  // setw
using namespace std;

// ============================ Q1 ============================
int hashFunction(int key, int tableSize)
{
    return key % tableSize;
}

// Q1: counts[i] = how many of the keys hash to slot i
vector<int> bucketCounts(const vector<int>& keys, int tableSize)
{
    vector<int> counts(tableSize, 0);       // tableSize zeros
    for (int k : keys) {
        int slot = hashFunction(k, tableSize);
        counts[slot]++;
    }
    return counts;
}

// ============================ given ============================
void printBuckets(const vector<int>& counts)
{
    int used = 0;                   // slots that got at least one key
    int most = 0;                   // the fullest slot
    cout << "  slot :";
    for (int i = 0; i < (int)counts.size(); i++)
        cout << setw(3) << i;
    cout << endl << "  count:";
    for (int c : counts) {
        cout << setw(3) << c;
        if (c > 0)
            used++;
        if (c > most)
            most = c;
    }
    cout << "   used " << used << " of " << counts.size()
         << ", max " << most << endl;
}