#include "avl_tree.h"

AVLTree::AVLTree() : root_(nullptr), size_(0) {}
AVLTree::~AVLTree() { destroy(root_); }
AVLTree::AVLTree(const AVLTree& o) : root_(cloneTree(o.root_)), size_(o.size_) {}
AVLTree& AVLTree::operator=(const AVLTree& o) {
    if (this != &o) { destroy(root_); root_ = cloneTree(o.root_); size_ = o.size_; }
    return *this;
}
void AVLTree::clear() { destroy(root_); root_ = nullptr; size_ = 0; }

void AVLTree::destroy(Node* n) {
    if (!n) return;
    destroy(n->left); destroy(n->right); delete n;
}
AVLTree::Node* AVLTree::cloneTree(const Node* n) {
    if (!n) return nullptr;
    Node* c = new Node(n->rec);
    c->height = n->height;
    c->left = cloneTree(n->left);
    c->right = cloneTree(n->right);
    return c;
}

void AVLTree::update(Node* n) {
    int hl = heightOf(n->left), hr = heightOf(n->right);
    n->height = 1 + (hl > hr ? hl : hr);
}

int AVLTree::compareKey(const HourRecord& a, const HourRecord& b) {
    if (a.hour != b.hour) return a.hour < b.hour ? -1 : 1;
    if (a.areaId != b.areaId) return a.areaId < b.areaId ? -1 : 1;
    return 0;
}

// Rotate right around y (x is y's left child). Before: y has left child x, x has children A and B,
// y's right child is C. After: x is the top, A is x's left, y is x's right, and B moves to y's left.
// The in-order order A, x, B, y, C does not change, only the shape.
AVLTree::Node* AVLTree::rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update(y); update(x);
    return x;
}
AVLTree::Node* AVLTree::rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update(x); update(y);
    return y;
}

AVLTree::Node* AVLTree::rebalance(Node* n) {
    update(n);
    int bf = balanceOf(n);
    if (bf > 1) {                                   // left-heavy
        if (balanceOf(n->left) < 0) n->left = rotateLeft(n->left);    // left-right case
        return rotateRight(n);
    }
    if (bf < -1) {                                  // right-heavy (the in-order-hours case)
        if (balanceOf(n->right) > 0) n->right = rotateRight(n->right); // right-left case
        return rotateLeft(n);
    }
    return n;
}

AVLTree::Node* AVLTree::insertNode(Node* n, const HourRecord& r, bool& added) {
    if (!n) { added = true; return new Node(r); }
    int c = compareKey(r, n->rec);
    if (c < 0)      n->left  = insertNode(n->left, r, added);
    else if (c > 0) n->right = insertNode(n->right, r, added);
    else { n->rec = r; added = false; return n; }     // same key: replace
    return rebalance(n);
}

void AVLTree::insert(const HourRecord& r) {
    bool added = false;
    root_ = insertNode(root_, r, added);
    if (added) size_++;
}

bool AVLTree::find(int hour, int areaId, HourRecord& out) const {
    HourRecord key{hour, areaId, false, false, 0};
    const Node* n = root_;
    while (n) {
        int c = compareKey(key, n->rec);
        if (c == 0) { out = n->rec; return true; }
        n = (c < 0) ? n->left : n->right;
    }
    return false;
}

void AVLTree::collectRange(const Node* n, int from, int to, vector<HourRecord>& out) {
    if (!n) return;
    if (n->rec.hour >= from) collectRange(n->left, from, to, out);   // left may still hold hour == from
    if (n->rec.hour >= from && n->rec.hour <= to) out.push_back(n->rec);
    if (n->rec.hour <= to) collectRange(n->right, from, to, out);
}
vector<HourRecord> AVLTree::range(int fromHour, int toHour) const {
    vector<HourRecord> out;
    if (fromHour <= toHour) collectRange(root_, fromHour, toHour, out);
    return out;
}

void AVLTree::collectAll(const Node* n, vector<HourRecord>& out) {
    if (!n) return;
    collectAll(n->left, out); out.push_back(n->rec); collectAll(n->right, out);
}
vector<HourRecord> AVLTree::inOrder() const {
    vector<HourRecord> out;
    collectAll(root_, out);
    return out;
}

int AVLTree::height() const { return heightOf(root_); }

bool AVLTree::checkNode(const Node* n, int& h) {
    if (!n) { h = 0; return true; }
    int hl, hr;
    if (!checkNode(n->left, hl) || !checkNode(n->right, hr)) return false;
    int diff = hl - hr;
    if (diff > 1 || diff < -1) return false;
    h = 1 + (hl > hr ? hl : hr);
    return h == n->height;
}
bool AVLTree::isBalanced() const { int h; return checkNode(root_, h); }
