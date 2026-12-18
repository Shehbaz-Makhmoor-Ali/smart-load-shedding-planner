#include <cassert>
#include <iostream>
#include "avl_tree.h"

static HourRecord rec(int hour, int area) { return HourRecord{hour, area, true, true, area}; }

int main() {
    // empty tree
    AVLTree t;
    HourRecord out;
    assert(t.size() == 0 && t.height() == 0 && t.isBalanced());
    assert(!t.find(1, 1, out));
    assert(t.range(1, 10).empty());

    // THE test from the plan: 1,000 records in increasing order must stay balanced
    // (a plain BST would become a linked list of height 1000)
    for (int i = 1; i <= 1000; i++) {
        t.insert(rec(i, 1));
        assert(t.isBalanced());
    }
    assert(t.size() == 1000);
    assert(t.height() <= 14);                 // AVL bound ~1.44*log2(1000) = ~14; a plain BST would give 1000
    cout << "height after 1000 in-order inserts: " << t.height() << "\n";

    // find
    assert(t.find(500, 1, out) && out.hour == 500);
    assert(!t.find(500, 2, out));             // same hour, other area
    assert(!t.find(1001, 1, out));

    // duplicate key replaces, size unchanged
    HourRecord changed = rec(500, 1); changed.powered = false;
    t.insert(changed);
    assert(t.size() == 1000);
    assert(t.find(500, 1, out) && !out.powered);

    // realistic log: 24 hours x 9 areas, hour-major order
    AVLTree log;
    for (int h = 1; h <= 24; h++) for (int a = 1; a <= 9; a++) log.insert(rec(h, a));
    assert(log.size() == 216 && log.isBalanced());
    vector<HourRecord> r = log.range(3, 5);
    assert(r.size() == 27);
    assert(r[0].hour == 3 && r[0].areaId == 1);
    assert(r[26].hour == 5 && r[26].areaId == 9);
    for (size_t i = 1; i < r.size(); i++)     // sorted by (hour, area)
        assert(r[i-1].hour < r[i].hour || (r[i-1].hour == r[i].hour && r[i-1].areaId < r[i].areaId));
    assert(log.range(5, 3).empty());          // reversed range
    assert(log.range(30, 40).empty());        // beyond the data
    assert(log.range(24, 99).size() == 9);

    // reverse order and scrambled order also stay balanced
    AVLTree rev, mix;
    for (int i = 500; i >= 1; i--) rev.insert(rec(i, 1));
    for (int i = 0; i < 500; i++) mix.insert(rec((i * 37) % 500 + 1, 1));   // 37 is coprime with 500: a permutation
    assert(rev.isBalanced() && mix.isBalanced() && rev.size() == 500 && mix.size() == 500);

    // in-order walk is sorted (this is what saveUsageLog relies on)
    vector<HourRecord> all = mix.inOrder();
    for (size_t i = 1; i < all.size(); i++) assert(all[i-1].hour < all[i].hour);

    // copy is independent
    AVLTree copy = log;
    copy.insert(rec(99, 1));
    assert(copy.size() == 217 && log.size() == 216);
    t.clear();
    assert(t.size() == 0);

    cout << "test_avl_tree: all passed\n";
}
