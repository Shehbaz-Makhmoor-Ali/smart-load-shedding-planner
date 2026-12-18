#include "hash_table.h"

HashTable::HashTable(int initialCapacity)
    : buckets_(initialCapacity < 4 ? 4 : initialCapacity), size_(0), collisions_(0),
      initialCapacity_(initialCapacity < 4 ? 4 : initialCapacity) {}

// FNV-1a: xor each byte in, then multiply by a prime. Spreads similar names ("Sector A", "Sector B") well.
unsigned int HashTable::hashString(const string& s) {
    unsigned int h = 2166136261u;
    for (size_t i = 0; i < s.size(); i++) {
        h ^= (unsigned char)s[i];
        h *= 16777619u;
    }
    return h;
}

int HashTable::indexFor(const string& key, int cap) const {
    return (int)(hashString(key) % (unsigned int)cap);
}

bool HashTable::insert(const string& key, int value) {
    if (find(key) != -1) return false;
    if ((size_ + 1) * 4 > capacity() * 3) grow();          // keep load factor <= 0.75
    vector<Entry>& chain = buckets_[indexFor(key, capacity())];
    if (!chain.empty()) collisions_++;                      // collision: chain it, nothing is overwritten
    chain.push_back(Entry{key, value});
    size_++;
    return true;
}

int HashTable::find(const string& key) const {
    const vector<Entry>& chain = buckets_[indexFor(key, capacity())];
    for (size_t i = 0; i < chain.size(); i++)
        if (chain[i].key == key) return chain[i].value;
    return -1;
}

void HashTable::grow() {
    vector<vector<Entry>> bigger(buckets_.size() * 2);
    int newCap = (int)bigger.size();
    for (size_t b = 0; b < buckets_.size(); b++)
        for (size_t i = 0; i < buckets_[b].size(); i++)
            bigger[indexFor(buckets_[b][i].key, newCap)].push_back(buckets_[b][i]);
    buckets_ = bigger;
}

void HashTable::clear() {
    buckets_.assign(initialCapacity_, vector<Entry>());
    size_ = 0;
    collisions_ = 0;
}
