#include <cassert>
#include <iostream>
#include "merge_sort.h"

int main() {
    // empty and single
    assert(MergeSort::rankDescending(vector<int>()).empty());
    assert(MergeSort::rankDescending(vector<int>{5}) == vector<int>{0});

    // the project's sample: hours off after hour 5, indexed by id (id 0 included)
    //                      id: 0  1  2  3  4  5  6  7  8  9
    vector<int> hoursOff =     {0, 0, 0, 2, 2, 2, 3, 3, 2, 0};
    vector<int> order = MergeSort::rankDescending(hoursOff);
    vector<int> expected = {6, 7, 3, 4, 5, 8, 0, 1, 2, 9};   // D drops id 0 -> 6 7 3 4 5 8 1 2 9
    assert(order == expected);

    // all equal: must stay in id order (stability)
    vector<int> same(8, 1);
    vector<int> o2 = MergeSort::rankDescending(same);
    for (int i = 0; i < 8; i++) assert(o2[i] == i);

    // already sorted ascending -> fully reversed, and a big input
    vector<int> big;
    for (int i = 0; i < 1000; i++) big.push_back(i % 37);
    vector<int> o3 = MergeSort::rankDescending(big);
    assert((int)o3.size() == 1000);
    for (int i = 1; i < 1000; i++) {
        int a = o3[i-1], b = o3[i];
        assert(big[a] > big[b] || (big[a] == big[b] && a < b));   // descending, ties by lower id
    }
    cout << "test_merge_sort: all passed\n";
}
