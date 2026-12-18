#include "scheduler.h"

// Written once: true if a must come out of the heap before b.
// A total order (score, then hoursWaiting, then smaller id), so results are repeatable.
bool MaxHeap::beats(const HeapItem& a, const HeapItem& b) {
    if (a.score        != b.score)        return a.score        > b.score;
    if (a.hoursWaiting != b.hoursWaiting) return a.hoursWaiting > b.hoursWaiting;
    return a.areaId < b.areaId;
}

void MaxHeap::siftUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (!beats(data_[i], data_[parent])) break;
        swap(data_[i], data_[parent]);
        i = parent;
    }
}

void MaxHeap::siftDown(int i) {
    int n = static_cast<int>(data_.size());
    for (;;) {
        int best = i, left = 2 * i + 1, right = 2 * i + 2;
        if (left  < n && beats(data_[left],  data_[best])) best = left;
        if (right < n && beats(data_[right], data_[best])) best = right;
        if (best == i) break;
        swap(data_[i], data_[best]);
        i = best;
    }
}

void MaxHeap::push(const HeapItem& item) {
    data_.push_back(item);
    siftUp(static_cast<int>(data_.size()) - 1);
}

bool MaxHeap::pop(HeapItem& out) {
    if (data_.empty()) return false;
    out = data_[0];
    data_[0] = data_.back();
    data_.pop_back();
    if (!data_.empty()) siftDown(0);
    return true;
}

bool MaxHeap::empty() const { return data_.empty(); }
int  MaxHeap::size()  const { return static_cast<int>(data_.size()); }

// Floyd's bottom-up build: sift down every parent, last parent first. O(V).
MaxHeap MaxHeap::build(const vector<HeapItem>& items) {
    MaxHeap h;
    h.data_ = items;
    for (int i = static_cast<int>(h.data_.size()) / 2 - 1; i >= 0; --i)
        h.siftDown(i);
    return h;
}
