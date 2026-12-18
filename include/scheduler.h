// include/scheduler.h  (Member B) - matches section 5 of the instructions.
#pragma once
#include <vector>
#include "types.h"

struct AreaState {            // what the scheduler is given each hour
    int  id;                  // areas[i].id == i, and index 0 is the source
    Priority priority;
    int  demandMW;            // demand for THIS hour
    bool reachable;           // from Grid::computeReachable()
    int  hoursWaiting;        // consecutive hours it needed power and did not get it
};

struct Allocation {
    vector<bool> powered;     // indexed by area id, size == areas.size()
    int  usedMW;
    bool criticalShortfall;   // true if some critical area could not be served
};

struct HeapItem {             // one entry in the heap
    int score;
    int hoursWaiting;         // first tie-break
    int areaId;               // second tie-break
};

// Max-heap on a plain array. 0-based: parent(i)=(i-1)/2, left=2i+1, right=2i+2.
// It only orders HeapItems; it knows nothing about the scoring rule.
class MaxHeap {
public:
    void push(const HeapItem& item);                  // O(log V)
    bool pop(HeapItem& out);                          // O(log V); false if empty
    bool empty() const;
    int  size() const;
    static MaxHeap build(const vector<HeapItem>& items);   // O(V) heapify

private:
    vector<HeapItem> data_;
    static bool beats(const HeapItem& a, const HeapItem& b);  // the ONE comparison
    void siftUp(int i);
    void siftDown(int i);
};

// FIFO queue of failed lines, singly linked list with head and tail pointers.
class RepairQueue {
public:
    RepairQueue() : head_(nullptr), tail_(nullptr), size_(0) {}
    ~RepairQueue();
    RepairQueue(const RepairQueue&) = delete;             // copying forbidden
    RepairQueue& operator=(const RepairQueue&) = delete;

    void enqueue(int from, int to);                   // O(1)
    bool dequeue(int& from, int& to);                 // O(1); false if empty
    bool contains(int a, int b) const;                // (a,b) same as (b,a)
    bool empty() const;
    int  size() const;

private:
    struct Node { int from, to; Node* next; };
    Node* head_;
    Node* tail_;
    int   size_;
};

class Scheduler {
public:
    int score(const AreaState& a) const;
    // Only DECIDES. No side effects: it never changes counters or the input.
    Allocation allocate(const vector<AreaState>& areas, int supplyMW) const;
};
