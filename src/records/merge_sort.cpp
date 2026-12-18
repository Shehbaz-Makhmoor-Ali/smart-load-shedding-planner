#include "merge_sort.h"

vector<int> MergeSort::rankDescending(const vector<int>& values) {
    int n = (int)values.size();
    vector<int> ids(n), tmp(n);
    for (int i = 0; i < n; i++) ids[i] = i;      // start in id order so ties stay lower-id-first
    sortRange(ids, tmp, values, 0, n);
    return ids;
}

// sorts ids[lo, hi) by values, descending
void MergeSort::sortRange(vector<int>& ids, vector<int>& tmp, const vector<int>& values, int lo, int hi) {
    if (hi - lo < 2) return;
    int mid = lo + (hi - lo) / 2;
    sortRange(ids, tmp, values, lo, mid);
    sortRange(ids, tmp, values, mid, hi);
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        // '>=' takes from the LEFT on a tie: that is what makes the sort stable
        if (values[ids[i]] >= values[ids[j]]) tmp[k++] = ids[i++];
        else                                  tmp[k++] = ids[j++];
    }
    while (i < mid) tmp[k++] = ids[i++];
    while (j < hi)  tmp[k++] = ids[j++];
    for (int t = lo; t < hi; t++) ids[t] = tmp[t];
}
