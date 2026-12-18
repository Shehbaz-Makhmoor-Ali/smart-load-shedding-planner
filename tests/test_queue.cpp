#include <cassert>
#include <cstdio>
#include "scheduler.h"

int main() {
    // FIFO; dequeue on empty returns false and changes nothing
    {
        RepairQueue q;
        int a = -1, b = -1;
        assert(q.empty() && q.size() == 0);
        assert(!q.dequeue(a, b) && a == -1 && b == -1);
        q.enqueue(0, 1); q.enqueue(2, 3); q.enqueue(4, 5);
        assert(q.size() == 3);
        assert(q.dequeue(a, b) && a == 0 && b == 1);
        q.enqueue(6, 7);
        assert(q.dequeue(a, b) && a == 2 && b == 3);
        assert(q.dequeue(a, b) && a == 4 && b == 5);
        assert(q.dequeue(a, b) && a == 6 && b == 7);
        assert(q.empty() && !q.dequeue(a, b));
        q.enqueue(1, 2);              // works again after emptying
        assert(q.dequeue(a, b) && a == 1 && b == 2);
    }
    // contains(a,b) is true for (b,a) too
    {
        RepairQueue q;
        q.enqueue(3, 8);
        assert(q.contains(3, 8) && q.contains(8, 3));
        assert(!q.contains(3, 9));
        int a, b; q.dequeue(a, b);
        assert(!q.contains(3, 8));
    }
    // 1,000 items in, 1,000 out (run with the address sanitizer)
    {
        RepairQueue q;
        for (int i = 0; i < 1000; ++i) q.enqueue(i, i + 1);
        assert(q.size() == 1000);
        int a, b;
        for (int i = 0; i < 1000; ++i) { assert(q.dequeue(a, b)); assert(a == i && b == i + 1); }
        assert(q.empty());
    }
    // Leftover nodes are freed by the destructor (ASan would report a leak)
    { RepairQueue q; q.enqueue(1, 2); q.enqueue(3, 4); }
    puts("test_queue: ALL PASSED");
    return 0;
}
