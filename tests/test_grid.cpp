#include "grid.h"
#include <cassert>

int main() {
    auto makeArea = [](int id, int demand) -> Area {
        Area a;
        a.id = id;
        a.name = "Area";
        a.priority = (id == 0) ? Priority::Critical : Priority::Residential;
        a.demandMW = demand;
        a.x = static_cast<float>(id * 10);
        a.y = 0.0f;
        return a;
    };

    // 1. Section 7 worked example: 6-area graph, all 4 reachability cases,
    //    loop vs bridge failure, reversed endpoints, repair, and Kruskal cost = 15
    {
        Grid g;
        for (int i = 0; i < 6; ++i) {
            assert(g.addArea(makeArea(i, (i == 0) ? 0 : 10)));
        }
        assert(g.areaCount() == 6);

        assert(g.addLine({0, 1, 4, true}));
        assert(g.addLine({1, 2, 3, true}));
        assert(g.addLine({0, 3, 5, true}));
        assert(g.addLine({3, 4, 2, true}));
        assert(g.addLine({2, 4, 6, true}));
        assert(g.addLine({4, 5, 1, true}));
        assert(g.lines().size() == 6);

        // Case 1: none failed -> 0, 1, 2, 3, 4, 5 reachable
        vector<bool> r = g.computeReachable();
        assert(r.size() == 6);
        for (int i = 0; i < 6; ++i) {
            assert(r[i]);
        }

        // Case 2: 0-3 failed (loop line) -> nobody cut off (3 reached via 0-1-2-4-3)
        assert(g.setLineWorking(0, 3, false));
        r = g.computeReachable();
        for (int i = 0; i < 6; ++i) {
            assert(r[i]);
        }

        // Case 3: 0-3 and 2-4 failed -> 0, 1, 2 reachable; 3, 4, 5 cut off
        assert(g.setLineWorking(2, 4, false));
        r = g.computeReachable();
        assert(r[0] && r[1] && r[2]);
        assert(!r[3] && !r[4] && !r[5]);

        // Repair 2-4 (reversed order) -> full reachability returns
        assert(g.setLineWorking(4, 2, true));
        r = g.computeReachable();
        for (int i = 0; i < 6; ++i) {
            assert(r[i]);
        }

        // Case 4: 0-1 and 0-3 failed -> 0 only reachable
        assert(g.setLineWorking(1, 0, false)); // reversed endpoints
        r = g.computeReachable();
        assert(r[0]);
        for (int i = 1; i < 6; ++i) {
            assert(!r[i]);
        }

        // Kruskal ignores working flag and does not modify grid state
        vector<Line> plan = g.cheapestPlan();
        assert(plan.size() == 5);
        int total = 0;
        for (size_t i = 0; i < plan.size(); ++i) {
            total += plan[i].buildCost;
        }
        assert(total == 15);
        // Verify deterministic sorted order of chosen lines: 4-5(1), 3-4(2), 1-2(3), 0-1(4), 0-3(5)
        assert(plan[0].from == 4 && plan[0].to == 5 && plan[0].buildCost == 1);
        assert(plan[1].from == 3 && plan[1].to == 4 && plan[1].buildCost == 2);
        assert(plan[2].from == 1 && plan[2].to == 2 && plan[2].buildCost == 3);
        assert(plan[3].from == 0 && plan[3].to == 1 && plan[3].buildCost == 4);
        assert(plan[4].from == 0 && plan[4].to == 3 && plan[4].buildCost == 5);

        // Grid reachability remains unchanged after cheapestPlan()
        r = g.computeReachable();
        assert(r[0] && !r[1]);

        // Repair 0-1 and 0-3, then fail bridge line 4-5 -> only area 5 is cut off
        assert(g.setLineWorking(0, 1, true));
        assert(g.setLineWorking(3, 0, true));
        assert(g.setLineWorking(4, 5, false));
        r = g.computeReachable();
        assert(r[0] && r[1] && r[2] && r[3] && r[4] && !r[5]);

        // Repair bridge line 4-5 -> full reachability restored
        assert(g.setLineWorking(5, 4, true));
        r = g.computeReachable();
        for (int i = 0; i < 6; ++i) {
            assert(r[i]);
        }

        // Unknown lines return false
        assert(!g.setLineWorking(0, 5, false));
        assert(!g.setLineWorking(0, 0, false));
        assert(!g.setLineWorking(-1, 0, false));
        assert(!g.setLineWorking(0, 6, false));
    }

    // 2. Source's only line failed and repaired
    {
        Grid g;
        for (int i = 0; i < 4; ++i) {
            assert(g.addArea(makeArea(i, (i == 0) ? 0 : 5)));
        }
        assert(g.addLine({0, 1, 2, true}));
        assert(g.addLine({1, 2, 2, true}));
        assert(g.addLine({2, 3, 2, true}));

        assert(g.setLineWorking(0, 1, false));
        vector<bool> r = g.computeReachable();
        assert(r[0]);
        assert(!r[1] && !r[2] && !r[3]);

        assert(g.setLineWorking(1, 0, true));
        r = g.computeReachable();
        assert(r[0] && r[1] && r[2] && r[3]);
    }

    // 3. Rejected inputs: duplicate/out-of-order area IDs, getArea bounds,
    //    unknown endpoints, self-loops, negative cost, and duplicate undirected lines
    {
        Grid g;
        assert(!g.addArea(makeArea(1, 10)));  // out-of-order
        assert(!g.addArea(makeArea(-1, 10))); // negative id
        assert(g.addArea(makeArea(0, 0)));
        assert(!g.addArea(makeArea(0, 5)));   // duplicate id
        assert(!g.addArea(makeArea(2, 5)));   // gap in ids
        assert(g.addArea(makeArea(1, 20)));
        assert(g.areaCount() == 2);

        assert(g.getArea(-1) == nullptr);
        assert(g.getArea(2) == nullptr);
        const Area* a0 = g.getArea(0);
        const Area* a1 = g.getArea(1);
        assert(a0 != nullptr && a0->id == 0 && a0->demandMW == 0);
        assert(a1 != nullptr && a1->id == 1 && a1->demandMW == 20);

        assert(!g.addLine({-1, 0, 1, true})); // unknown from
        assert(!g.addLine({0, -1, 1, true})); // unknown to
        assert(!g.addLine({0, 2, 1, true}));  // unknown to (>= areaCount)
        assert(!g.addLine({2, 0, 1, true}));  // unknown from (>= areaCount)
        assert(!g.addLine({0, 0, 1, true}));  // self-loop
        assert(!g.addLine({0, 1, -1, true})); // negative buildCost

        assert(g.addLine({0, 1, 0, false}));  // cost 0 and initially failed are valid
        assert(!g.addLine({0, 1, 3, true}));  // duplicate (a, b)
        assert(!g.addLine({1, 0, 3, true}));  // duplicate (b, a)
        assert(g.lines().size() == 1);

        // Initially non-working line: BFS does not cross it, Kruskal still uses it
        vector<bool> rInit = g.computeReachable();
        assert(rInit[0] && !rInit[1]);
        vector<Line> pInit = g.cheapestPlan();
        assert(pInit.size() == 1 && pInit[0].buildCost == 0);
        assert(g.setLineWorking(0, 1, true));
        rInit = g.computeReachable();
        assert(rInit[0] && rInit[1]);
    }

    // 4. Disconnected graph returns a spanning forest, plus 0-area and 1-area grids
    {
        Grid emptyGrid;
        assert(emptyGrid.computeReachable().empty());
        assert(emptyGrid.cheapestPlan().empty());

        Grid singleGrid;
        assert(singleGrid.addArea(makeArea(0, 0)));
        vector<bool> r1 = singleGrid.computeReachable();
        assert(r1.size() == 1 && r1[0]);
        assert(singleGrid.cheapestPlan().empty());

        Grid forestGrid;
        for (int i = 0; i < 6; ++i) {
            assert(forestGrid.addArea(makeArea(i, (i == 0) ? 0 : 10)));
        }
        // Component A: {0, 1}; Component B: {2, 3, 4} with a cycle; Component C: {5} isolated
        assert(forestGrid.addLine({0, 1, 3, true}));
        assert(forestGrid.addLine({2, 3, 2, true}));
        assert(forestGrid.addLine({3, 4, 1, true}));
        assert(forestGrid.addLine({2, 4, 5, true}));

        vector<bool> rf = forestGrid.computeReachable();
        assert(rf[0] && rf[1]);
        assert(!rf[2] && !rf[3] && !rf[4] && !rf[5]);

        vector<Line> forest = forestGrid.cheapestPlan();
        assert(forest.size() == 3); // 1 edge in A + 2 edges in B (< V - 1)
        int forestCost = 0;
        for (size_t i = 0; i < forest.size(); ++i) {
            forestCost += forest[i].buildCost;
        }
        assert(forestCost == 6);
    }

    // 5. Tie-break determinism by (buildCost, from, to)
    {
        Grid g;
        for (int i = 0; i < 3; ++i) {
            assert(g.addArea(makeArea(i, (i == 0) ? 0 : 5)));
        }
        assert(g.addLine({1, 2, 10, true}));
        assert(g.addLine({0, 2, 10, true}));
        assert(g.addLine({0, 1, 10, true}));

        vector<Line> plan = g.cheapestPlan();
        assert(plan.size() == 2);
        assert(plan[0].from == 0 && plan[0].to == 1);
        assert(plan[1].from == 0 && plan[1].to == 2);
    }

    // 6. 1,000-area chain: iterative BFS performance and no stack overflow
    {
        const int N = 1000;
        Grid g;
        for (int i = 0; i < N; ++i) {
            assert(g.addArea(makeArea(i, (i == 0) ? 0 : 1)));
        }
        for (int i = 0; i < N - 1; ++i) {
            assert(g.addLine({i, i + 1, (i % 7) + 1, true}));
        }

        vector<bool> r = g.computeReachable();
        assert(static_cast<int>(r.size()) == N);
        for (int i = 0; i < N; ++i) {
            assert(r[i]);
        }

        assert(g.setLineWorking(500, 499, false));
        r = g.computeReachable();
        for (int i = 0; i < 500; ++i) {
            assert(r[i]);
        }
        for (int i = 500; i < N; ++i) {
            assert(!r[i]);
        }

        assert(g.setLineWorking(499, 500, true));
        r = g.computeReachable();
        for (int i = 0; i < N; ++i) {
            assert(r[i]);
        }

        vector<Line> plan = g.cheapestPlan();
        assert(static_cast<int>(plan.size()) == N - 1);
    }

    return 0;
}
