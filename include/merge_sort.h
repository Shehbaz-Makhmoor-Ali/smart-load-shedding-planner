#pragma once
#include "types.h"
class MergeSort {
public:
    // Returns the indices 0..n-1 of 'values', largest value first. Stable: equal values keep the lower index first.
    static vector<int> rankDescending(const vector<int>& values);
private:
    static void sortRange(vector<int>& ids, vector<int>& tmp, const vector<int>& values, int lo, int hi);
};
