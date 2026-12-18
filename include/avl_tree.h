#pragma once
#include "hour_record.h"
// AVL tree of HourRecord, key = (hour, areaId): hour first, then areaId.
// Inserting an existing key replaces the record. No deletion (the log is append-only).
class AVLTree {
public:
    AVLTree();
    ~AVLTree();
    AVLTree(const AVLTree& other);
    AVLTree& operator=(const AVLTree& other);

    void insert(const HourRecord& r);                                  // O(log n)
    bool find(int hour, int areaId, HourRecord& out) const;            // O(log n)
    vector<HourRecord> range(int fromHour, int toHour) const;          // inclusive, sorted, O(log n + k)
    vector<HourRecord> inOrder() const;                                // everything, sorted
    int  size() const { return size_; }
    int  height() const;                                               // empty tree = 0
    bool isBalanced() const;                                           // checks every node (for tests)
    void clear();
private:
    struct Node {
        HourRecord rec; int height; Node* left; Node* right;
        explicit Node(const HourRecord& r) : rec(r), height(1), left(nullptr), right(nullptr) {}
    };
    Node* root_;
    int size_;
    static int  heightOf(const Node* n) { return n ? n->height : 0; }
    static int  balanceOf(const Node* n) { return n ? heightOf(n->left) - heightOf(n->right) : 0; }
    static void update(Node* n);
    static int  compareKey(const HourRecord& a, const HourRecord& b);
    static Node* rotateRight(Node* y);
    static Node* rotateLeft(Node* x);
    static Node* rebalance(Node* n);
    static Node* insertNode(Node* n, const HourRecord& r, bool& added);
    static void destroy(Node* n);
    static Node* cloneTree(const Node* n);
    static void collectRange(const Node* n, int from, int to, vector<HourRecord>& out);
    static void collectAll(const Node* n, vector<HourRecord>& out);
    static bool checkNode(const Node* n, int& h);
};
