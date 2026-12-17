#include "grid.h"
#include <cassert>

int main() {
    // 1. Initial disjointness and self-unite rejection
    {
        DSU dsu(5);
        for (int i = 0; i < 5; ++i) {
            assert(dsu.find(i) == i);
            assert(!dsu.unite(i, i));
        }
    }

    // 2. Basic unite, same-root check, and duplicate unite returning false
    {
        DSU dsu(4);
        assert(dsu.unite(0, 1));
        assert(dsu.find(0) == dsu.find(1));
        assert(!dsu.unite(0, 1));
        assert(!dsu.unite(1, 0));
        assert(dsu.find(0) != dsu.find(2));
    }

    // 3. Transitive unions and union by size
    {
        DSU dsu(6);
        assert(dsu.unite(0, 1));
        assert(dsu.unite(2, 3));
        assert(dsu.unite(3, 4)); // component {2,3,4} has size 3 vs {0,1} size 2
        assert(dsu.unite(1, 2));
        int root = dsu.find(0);
        for (int i = 0; i <= 4; ++i) {
            assert(dsu.find(i) == root);
        }
        assert(dsu.find(5) != root);
        assert(!dsu.unite(0, 4));
    }

    // 4. Larger chain (1,000 elements) with path compression
    {
        const int N = 1000;
        DSU dsu(N);
        for (int i = 0; i < N - 1; ++i) {
            assert(dsu.unite(i, i + 1));
        }
        int root = dsu.find(0);
        for (int i = 1; i < N; ++i) {
            assert(dsu.find(i) == root);
        }
        assert(!dsu.unite(0, N - 1));
    }

    // 5. Boundary safety for empty/negative DSU and out-of-range indices
    {
        DSU empty(0);
        assert(empty.find(0) == -1);
        assert(!empty.unite(0, 0));

        DSU neg(-3);
        assert(neg.find(0) == -1);

        DSU dsu(3);
        assert(dsu.find(-1) == -1);
        assert(dsu.find(3) == -1);
        assert(!dsu.unite(-1, 1));
        assert(!dsu.unite(1, 3));
    }

    return 0;
}
