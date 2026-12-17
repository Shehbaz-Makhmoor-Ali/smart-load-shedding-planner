#include "grid.h"

int Grid::findLineIndex(int a, int b) const {
    int n = areaCount();
    if (a < 0 || a >= n || b < 0 || b >= n || a == b) {
        return -1;
    }
    const vector<int>& adjList = (adj_[a].size() <= adj_[b].size()) ? adj_[a] : adj_[b];
    for (size_t i = 0; i < adjList.size(); ++i) {
        int idx = adjList[i];
        const Line& line = lines_[idx];
        if ((line.from == a && line.to == b) || (line.from == b && line.to == a)) {
            return idx;
        }
    }
    return -1;
}

bool Grid::addArea(const Area& a) {
    if (a.id != areaCount()) {
        return false;
    }
    areas_.push_back(a);
    adj_.push_back(vector<int>());
    return true;
}

bool Grid::addLine(const Line& l) {
    int n = areaCount();
    if (l.from < 0 || l.from >= n || l.to < 0 || l.to >= n) {
        return false;
    }
    if (l.from == l.to) {
        return false;
    }
    if (l.buildCost < 0) {
        return false;
    }
    if (findLineIndex(l.from, l.to) != -1) {
        return false;
    }

    int idx = static_cast<int>(lines_.size());
    lines_.push_back(l);
    adj_[l.from].push_back(idx);
    adj_[l.to].push_back(idx);
    return true;
}

bool Grid::setLineWorking(int a, int b, bool working) {
    int idx = findLineIndex(a, b);
    if (idx == -1) {
        return false;
    }
    lines_[idx].working = working;
    return true;
}

int Grid::areaCount() const {
    return static_cast<int>(areas_.size());
}

const Area* Grid::getArea(int id) const {
    if (id < 0 || id >= areaCount()) {
        return nullptr;
    }
    return &areas_[id];
}

const vector<Line>& Grid::lines() const {
    return lines_;
}

vector<bool> Grid::computeReachable() const {
    int n = areaCount();
    vector<bool> seen(n, false);
    if (n == 0) {
        return seen;
    }

    // Iterative BFS using a vector and head index avoids recursion stack overflow
    // and avoids depending on STL <queue>. Area 0 is always reachable.
    vector<int> q;
    q.reserve(n);
    seen[0] = true;
    q.push_back(0);

    size_t head = 0;
    while (head < q.size()) {
        int u = q[head++];
        const vector<int>& incident = adj_[u];
        for (size_t i = 0; i < incident.size(); ++i) {
            const Line& line = lines_[incident[i]];
            if (!line.working) {
                continue;
            }
            int v = (line.from == u) ? line.to : line.from;
            if (!seen[v]) {
                seen[v] = true;
                q.push_back(v);
            }
        }
    }

    return seen;
}

bool Grid::lineLess(const Line& a, const Line& b) {
    if (a.buildCost != b.buildCost) {
        return a.buildCost < b.buildCost;
    }
    if (a.from != b.from) {
        return a.from < b.from;
    }
    return a.to < b.to;
}

void Grid::mergeLines(vector<Line>& arr, vector<Line>& tmp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (!lineLess(arr[j], arr[i])) {
            tmp[k++] = arr[i++];
        } else {
            tmp[k++] = arr[j++];
        }
    }
    while (i <= mid) {
        tmp[k++] = arr[i++];
    }
    while (j <= right) {
        tmp[k++] = arr[j++];
    }
    for (int idx = left; idx <= right; ++idx) {
        arr[idx] = tmp[idx];
    }
}

void Grid::mergeSortLines(vector<Line>& arr, vector<Line>& tmp, int left, int right) {
    if (left >= right) {
        return;
    }
    int mid = left + (right - left) / 2;
    mergeSortLines(arr, tmp, left, mid);
    mergeSortLines(arr, tmp, mid + 1, right);
    mergeLines(arr, tmp, left, mid, right);
}

vector<Line> Grid::cheapestPlan() const {
    int n = areaCount();
    vector<Line> chosen;
    if (n <= 1 || lines_.empty()) {
        return chosen;
    }

    vector<Line> sorted = lines_;
    vector<Line> tmp(sorted.size());
    mergeSortLines(sorted, tmp, 0, static_cast<int>(sorted.size()) - 1);

    DSU dsu(n);
    chosen.reserve(n - 1);

    // Kruskal runs over all lines regardless of their working flag.
    // If the grid is disconnected, this returns a spanning forest (< V - 1 lines).
    for (size_t i = 0; i < sorted.size(); ++i) {
        if (dsu.unite(sorted[i].from, sorted[i].to)) {
            chosen.push_back(sorted[i]);
            if (static_cast<int>(chosen.size()) == n - 1) {
                break;
            }
        }
    }

    return chosen;
}
