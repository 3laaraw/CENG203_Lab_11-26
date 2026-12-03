#include "Labs.h"
#include "../Hash/HashFunctions.h"
#include "../Hash/HashTableChaining.h"
#include "../Hash/HashTableOpen.h"
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

// Q6 is a prediction question: its block stays switched off until
// your predictions are written down. Then change false to true.
const bool SHOW_Q6 = false;

// Q6: the first n keys into 1009 slots - average and max probes
vector<int> w8RandomKeys(int n)
{
    vector<int> keys;
    unsigned int x = 1223;                  // the seed
    while ((int)keys.size() < n) {
        x = x * 1103515245u + 12345u;       // unsigned: wraps around
        int key = (int)(x >> 8) % 100000;   // 0 ... 99999
        bool isNew = true;
        for (int k : keys)
            if (k == key)
                isNew = false;
        if (isNew)
            keys.push_back(key);
    }
    return keys;
}

// Q1: prints the keys and how they spread over tableSize slots
void w8Buckets(const vector<int>& keys, int tableSize)
{
    cout << "[Q1] keys";
    for (int k : keys)
        cout << " " << k;
    cout << ", table size " << tableSize << ":" << endl;
    printBuckets(bucketCounts(keys, tableSize));
}

// Q3-Q5, Q7: inserts the keys one by one, prints the probes of each
void w8InsertAll(const char* tag, HashTableOpen& t,
                 const vector<int>& keys)
{
    int total = 0;
    int most = 0;
    cout << tag << " probes ";
    for (int k : keys) {
        int probes = 0;
        bool ok = t.insert(k, probes);
        cout << " " << k << ":" << probes;
        if (!ok)
            cout << " FAILED";
        total += probes;
        if (probes > most)
            most = probes;
    }
    cout << endl << tag << " total " << total << "  max " << most
         << "  load factor " << t.loadFactor() << endl;
    t.printTable();
}

// Q6: the first n keys into 1009 slots - average and max probes
void w8Measure(const vector<int>& keys, int n)
{
    const HashTableOpen::Mode modes[] = { HashTableOpen::LINEAR,
        HashTableOpen::QUADRATIC, HashTableOpen::DOUBLE_HASH };
    cout << "[Q6] " << (double)n / 1009;
    for (HashTableOpen::Mode m : modes) {
        HashTableOpen t(1009, m, 97);       // R = 97, far below 1009
        int total = 0;
        int most = 0;
        int failed = 0;
        for (int i = 0; i < n; i++) {
            int probes = 0;
            if (!t.insert(keys[i], probes))
                failed++;
            total += probes;
            if (probes > most)
                most = probes;
        }
        cout << setw(8) << (double)total / n << " /" << setw(4) << most;
        if (failed > 0)
            cout << " (" << failed << " failed)";
    }
    HashTableChaining c(1009);
    for (int i = 0; i < n; i++)
        c.insert(keys[i]);
    cout << setw(12) << c.longestChain() << endl;
}

void runWeek08()
{
    cout << "--- Week 8: Hashing and Hash Tables ---" << endl;
    ios::fmtflags oldFlags = cout.flags();  // restored at the end
    streamsize oldPrecision = cout.precision();
    cout << boolalpha << fixed << setprecision(2);
    vector<int> keys = { 23, 43, 12, 56, 99, 21 };
    vector<int> fives = { 15, 25, 35, 45, 55, 65 };
    vector<int> elevens = { 11, 22, 33, 44, 55, 66, 77 };  // all home 0

    // ---------- Q1: the hash function ----------
    cout << "[Q1] hashFunction(23, 10) = " << hashFunction(23, 10)
         << "  hashFunction(23, 11) = " << hashFunction(23, 11) << endl;
    w8Buckets(keys, 10);
    w8Buckets(keys, 11);
    w8Buckets(fives, 10);
    w8Buckets(fives, 11);

    // ---------- Q2: separate chaining ----------
    HashTableChaining chain(11);
    for (int k : keys)
        chain.insert(k);
    bool ok = chain.insert(21);
    cout << "[Q2] insert(21) again = " << ok << endl;
    chain.printTable();
    cout << "[Q2] search(56) = " << chain.search(56)
         << "  search(34) = " << chain.search(34) << endl;
    cout << "[Q2] keys " << chain.keyCount() << "  load factor "
         << chain.loadFactor() << "  longest chain "
         << chain.longestChain() << endl;
    vector<int> many = w8RandomKeys(1000);
    const int counts[] = { 11, 22, 55, 110 };
    for (int n : counts) {
        HashTableChaining big(11);
        for (int i = 0; i < n; i++)
            big.insert(many[i]);
        cout << "[Q2] " << setw(3) << n << " keys in 11 slots: "
             << "load factor " << big.loadFactor()
             << "  longest chain " << big.longestChain() << endl;
    }

    // ---------- Q3: linear probing ----------
    HashTableOpen linear(11, HashTableOpen::LINEAR);
    w8InsertAll("[Q3]", linear, keys);
    int probes = 0;
    bool found = linear.search(56, probes);     // first search, then
    cout << "[Q3] search(56) = " << found       // print: Week 5 rule
         << " (" << probes << " probes)";
    found = linear.search(34, probes);
    cout << "  search(34) = " << found << " (" << probes << " probes)"
         << endl;
    HashTableOpen linear2(11, HashTableOpen::LINEAR);
    w8InsertAll("[Q3]", linear2, elevens);

    // ---------- Q4: quadratic probing ----------
    HashTableOpen quad(11, HashTableOpen::QUADRATIC);
    w8InsertAll("[Q4]", quad, keys);
    HashTableOpen quad2(11, HashTableOpen::QUADRATIC);
    w8InsertAll("[Q4]", quad2, elevens);
    cout << "[Q4] probe sequence of 77: ";
    quad2.printProbeSequence(77);
    cout << endl;

    // ---------- Q5: double hashing ----------
    HashTableOpen dbl(11, HashTableOpen::DOUBLE_HASH);     // R = 7
    cout << "[Q5] hash2(12) = " << dbl.hash2(12) << "  hash2(56) = "
         << dbl.hash2(56) << "  hash2(21) = " << dbl.hash2(21) << endl;
    w8InsertAll("[Q5]", dbl, keys);
    HashTableOpen dbl2(11, HashTableOpen::DOUBLE_HASH);
    w8InsertAll("[Q5]", dbl2, elevens);
    HashTableOpen dbl10(10, HashTableOpen::DOUBLE_HASH);   // NOT prime
    w8InsertAll("[Q5]", dbl10, { 13, 18, 23 });
    cout << "[Q5] size 10, sequence of 23: ";
    dbl10.printProbeSequence(23);
    cout << endl << "[Q5] size 11, sequence of 23: ";
    dbl.printProbeSequence(23);
    cout << endl;

    // ---------- Q6: the table gets full (needs SHOW_Q6) ----------
    if (SHOW_Q6) {
        cout << "[Q6]             linear     quadratic        double"
             << "    chaining" << endl;
        cout << "[Q6] load     avg / max     avg / max     avg / max"
             << "     longest" << endl;
        const int sizes[] = { 252, 505, 757, 908, 999 };
        for (int n : sizes)
            w8Measure(many, n);
    }

    // ---------- Q7: remove ----------
    ok = linear.remove(12);
    bool again = linear.remove(12);
    cout << "[Q7] remove(12) = " << ok << "  remove(12) again = " << again
         << endl;
    linear.printTable();
    found = linear.search(56, probes);
    cout << "[Q7] search(56) = " << found << " (" << probes << " probes)";
    found = linear.search(21, probes);
    cout << "  search(21) = " << found << " (" << probes << " probes)"
         << endl;
    found = linear.search(34, probes);
    cout << "[Q7] search(34) = " << found << " (" << probes << " probes)"
         << endl;
    w8InsertAll("[Q7]", linear, { 34 });
    ok = chain.remove(12);
    cout << "[Q7] chaining: remove(12) = " << ok << "  search(56) = "
         << chain.search(56) << "  keys " << chain.keyCount() << endl;

    cout.flags(oldFlags);
    cout.precision(oldPrecision);
}