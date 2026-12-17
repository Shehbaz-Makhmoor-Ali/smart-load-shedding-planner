// include/grid.h
#pragma once
#include <vector>
#include "types.h"

class DSU {                                  // union-find: write it yourself
public:
    explicit DSU(int n);
    int  find(int x);                        // with path compression
    bool unite(int a, int b);                // false if already in the same set

private:
    vector<int> parent_;
    vector<int> size_;
};

class Grid {
public:
    bool addArea(const Area& a);             // false unless a.id == areaCount()
    bool addLine(const Line& l);             // false: unknown end, a == b,
                                             //        duplicate, or cost < 0
    bool setLineWorking(int a, int b, bool working); // false if no such line

    int                 areaCount() const;
    const Area*         getArea(int id) const;       // nullptr if unknown
    const vector<Line>& lines() const;

    // BFS from area 0 over WORKING lines only.
    // result.size() == areaCount(); result[id] == true means reachable.
    vector<bool> computeReachable() const;

    // Kruskal over ALL lines (ignores the "working" flag).
    // Planning view only: it never changes the grid.
    vector<Line> cheapestPlan() const;

private:
    vector<Area>        areas_;
    vector<Line>        lines_;
    vector<vector<int>> adj_;                // adj_[u] holds indexes into lines_

    int findLineIndex(int a, int b) const;
    static bool lineLess(const Line& a, const Line& b);
    static void mergeLines(vector<Line>& arr, vector<Line>& tmp, int left, int mid, int right);
    static void mergeSortLines(vector<Line>& arr, vector<Line>& tmp, int left, int right);
};
