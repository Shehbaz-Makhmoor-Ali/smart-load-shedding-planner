#include <cassert>
#include <cstdio>
#include <cstdlib>
#include "scheduler.h"

static HeapItem H(int score, int wait, int id) { return HeapItem{score, wait, id}; }

int main() {
    // Push 5,1,9,3,7 then pop everything -> 9,7,5,3,1
    {
        MaxHeap h;
        int v[] = {5, 1, 9, 3, 7};
        for (int i = 0; i < 5; ++i) h.push(H(v[i], 0, i));
        int expect[] = {9, 7, 5, 3, 1};
        HeapItem out;
        for (int e : expect) { assert(h.pop(out)); assert(out.score == e); }
        assert(h.empty());
    }
    // Tie-breaks: score, then hoursWaiting, then smaller id
    {
        MaxHeap h;
        h.push(H(6, 0, 3)); h.push(H(6, 1, 5)); h.push(H(6, 1, 2)); h.push(H(8, 0, 9));
        HeapItem out;
        h.pop(out); assert(out.areaId == 9);   // highest score
        h.pop(out); assert(out.areaId == 2);   // waited 1, smaller id
        h.pop(out); assert(out.areaId == 5);   // waited 1
        h.pop(out); assert(out.areaId == 3);   // waited 0
    }
    // Empty pop returns false; single element works
    {
        MaxHeap h; HeapItem out;
        assert(!h.pop(out));
        h.push(H(4, 0, 1));
        assert(h.size() == 1 && h.pop(out) && out.areaId == 1 && h.empty());
        assert(!h.pop(out));
    }
    // build gives the same pop order as pushing one by one
    {
        vector<HeapItem> items;
        srand(7);
        for (int i = 0; i < 50; ++i) items.push_back(H(rand() % 20, rand() % 5, i));
        MaxHeap a = MaxHeap::build(items), b;
        for (const HeapItem& it : items) b.push(it);
        assert(a.size() == b.size());
        HeapItem x, y;
        while (a.pop(x)) { assert(b.pop(y)); assert(x.areaId == y.areaId); }
        assert(b.empty());
    }
    // 1,000 random items pop in non-increasing order
    {
        vector<HeapItem> items;
        srand(42);
        for (int i = 0; i < 1000; ++i) items.push_back(H(rand() % 100, rand() % 10, i));
        MaxHeap h = MaxHeap::build(items);
        HeapItem prev, cur;
        assert(h.pop(prev));
        int count = 1;
        while (h.pop(cur)) {
            assert(prev.score >= cur.score);
            if (prev.score == cur.score) assert(prev.hoursWaiting >= cur.hoursWaiting);
            prev = cur; ++count;
        }
        assert(count == 1000);
    }
    puts("test_heap: ALL PASSED");
    return 0;
}
