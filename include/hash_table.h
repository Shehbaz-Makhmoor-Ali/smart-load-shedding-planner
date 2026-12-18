#pragma once
#include "types.h"
// Hash table: area name -> area id. Separate chaining, FNV-1a hash, doubles when load factor > 0.75.
// Values must be >= 0 (find() returns -1 for "absent").
class HashTable {
public:
    explicit HashTable(int initialCapacity = 16);
    bool insert(const string& key, int value);   // false (and no change) if key already exists
    int  find(const string& key) const;          // -1 if absent
    void clear();                                // empties the table, back to initial capacity
    int  size() const { return size_; }
    int  capacity() const { return (int)buckets_.size(); }
    int  collisionCount() const { return collisions_; }   // inserts that landed in a non-empty bucket
private:
    struct Entry { string key; int value; };
    vector<vector<Entry>> buckets_;
    int size_;
    int collisions_;
    int initialCapacity_;
    static unsigned int hashString(const string& s);
    int  indexFor(const string& key, int cap) const;
    void grow();
};
