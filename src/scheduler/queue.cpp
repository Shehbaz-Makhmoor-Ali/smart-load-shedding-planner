#include "scheduler.h"

RepairQueue::~RepairQueue() {
    int a, b;
    while (dequeue(a, b)) {}
}

void RepairQueue::enqueue(int from, int to) {
    Node* n = new Node{from, to, nullptr};
    if (tail_) tail_->next = n; else head_ = n;
    tail_ = n;
    ++size_;
}

bool RepairQueue::dequeue(int& from, int& to) {
    if (!head_) return false;            // empty: change nothing
    Node* n = head_;
    from = n->from;
    to = n->to;
    head_ = n->next;
    if (!head_) tail_ = nullptr;
    delete n;
    --size_;
    return true;
}

bool RepairQueue::contains(int a, int b) const {
    for (Node* n = head_; n; n = n->next)
        if ((n->from == a && n->to == b) || (n->from == b && n->to == a)) return true;
    return false;
}

bool RepairQueue::empty() const { return head_ == nullptr; }
int  RepairQueue::size()  const { return size_; }
