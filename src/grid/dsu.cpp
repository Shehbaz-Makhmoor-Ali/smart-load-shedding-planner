#include "grid.h"

DSU::DSU(int n) {
    if (n < 0) {
        n = 0;
    }
    parent_.resize(n);
    size_.resize(n, 1);
    for (int i = 0; i < n; ++i) {
        parent_[i] = i;
    }
}

int DSU::find(int x) {
    if (x < 0 || x >= static_cast<int>(parent_.size())) {
        return -1;
    }
    if (parent_[x] != x) {
        parent_[x] = find(parent_[x]);
    }
    return parent_[x];
}

bool DSU::unite(int a, int b) {
    int ra = find(a);
    int rb = find(b);
    if (ra < 0 || rb < 0 || ra == rb) {
        return false;
    }
    // Attach the smaller tree under the larger tree to keep height O(log N).
    if (size_[ra] < size_[rb]) {
        int tmp = ra;
        ra = rb;
        rb = tmp;
    }
    parent_[rb] = ra;
    size_[ra] += size_[rb];
    return true;
}
