#include <cassert>
#include <iostream>
#include "hash_table.h"

int main() {
    HashTable t(4);                                   // tiny capacity on purpose: forces collisions and resizes
    assert(t.find("Sector A") == -1);                 // empty table
    assert(t.insert("Sector A", 4));
    assert(t.insert("Sector B", 5));
    assert(!t.insert("Sector A", 99));                // duplicate rejected
    assert(t.find("Sector A") == 4);                  // old value untouched
    assert(t.find("Sector B") == 5);
    assert(t.find("sector a") == -1);                 // case-sensitive

    for (int i = 0; i < 1000; i++) assert(t.insert("Area" + to_string(i), i));
    assert(t.size() == 1002);
    for (int i = 0; i < 1000; i++) assert(t.find("Area" + to_string(i)) == i);   // nothing lost after resizes
    assert(t.find("Area1000") == -1);
    assert(t.capacity() >= 1002 * 4 / 3);             // load factor stayed <= 0.75
    cout << "collisions while inserting: " << t.collisionCount() << ", capacity: " << t.capacity() << "\n";

    t.clear();
    assert(t.size() == 0 && t.find("Sector A") == -1);
    cout << "test_hash_table: all passed\n";
}
