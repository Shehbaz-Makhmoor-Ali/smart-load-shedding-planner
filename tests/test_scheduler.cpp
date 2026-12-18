// Build normally for the skip rule; build with -DSCHED_STOP_RULE for the stop-rule test.
#include <cassert>
#include <cstdio>
#include "scheduler.h"

static AreaState S(int id, Priority p, int demand, bool reach = true, int wait = 0) {
    return AreaState{id, p, demand, reach, wait};
}
#ifndef SCHED_STOP_RULE
// Source (id 0) + hospital (id 1, 10 MW) + School 2, Market 3, Sector A 4, Factory 5
static vector<AreaState> city(int wSch, int wMkt, int wSec, int wFac) {
    return { S(0, Priority::Industrial, 0), S(1, Priority::Critical, 10),
             S(2, Priority::Essential, 6, true, wSch),
             S(3, Priority::Residential, 8, true, wMkt),
             S(4, Priority::Residential, 9, true, wSec),
             S(5, Priority::Industrial, 12, true, wFac) };
}
#endif
static void expectPowered(const Allocation& r, const vector<int>& on, size_t n) {
    assert(r.powered.size() == n);
    for (size_t i = 0; i < n; ++i) {
        bool want = false;
        for (int id : on) if (id == static_cast<int>(i)) want = true;
        assert(r.powered[i] == want);
    }
}

int main() {
    Scheduler s;
#ifdef SCHED_STOP_RULE
    {   // Stop rule: supply 10, demands 6,5,4 -> only the 6
        vector<AreaState> a = { S(0, Priority::Industrial, 0), S(1, Priority::Residential, 6),
                                S(2, Priority::Residential, 5), S(3, Priority::Residential, 4) };
        // equal score; smaller id first -> order 6, 5, 4
        Allocation r = s.allocate(a, 10);
        expectPowered(r, {1}, 4);
        assert(r.usedMW == 6);
    }
    puts("test_scheduler (stop rule): PASSED");
    return 0;
#else
    // ---- five-hour worked example (supply 30, hospital 10 -> 20 MW for the rest) ----
    {
        struct Hour { int w[4]; vector<int> on; int used; };
        Hour hours[5] = {
            {{0,0,0,0}, {1,2,3},   24},   // School, Market
            {{0,0,1,1}, {1,2,4},   25},   // School, Sector A
            {{0,1,0,2}, {1,2,5},   28},   // School, Factory
            {{0,2,1,0}, {1,2,3},   24},   // Market, School
            {{0,0,2,1}, {1,2,4},   25},   // Sector A, School
        };
        for (int h = 0; h < 5; ++h) {
            vector<AreaState> a = city(hours[h].w[0], hours[h].w[1], hours[h].w[2], hours[h].w[3]);
            Allocation r = s.allocate(a, 30);
            expectPowered(r, hours[h].on, 6);
            assert(r.usedMW == hours[h].used);
            assert(!r.criticalShortfall);
        }
        // tie-break spot checks from the table
        vector<AreaState> a = city(0, 0, 1, 1);          // hour 2: Market and Factory both 6
        assert(s.score(a[3]) == 6 && s.score(a[5]) == 6);
    }
    // ---- skip rule: supply 10, demands 6,5,4 all Residential, waiting 0 -> 6 and 4 ----
    {
        vector<AreaState> a = { S(0, Priority::Industrial, 0), S(1, Priority::Residential, 6),
                                S(2, Priority::Residential, 5), S(3, Priority::Residential, 4) };
        Allocation r = s.allocate(a, 10);
        expectPowered(r, {1, 3}, 4);
        assert(r.usedMW == 10);
        // greedy limitation: demands 6,5,5 -> only 6 used
        a[3].demandMW = 5;
        r = s.allocate(a, 10);
        assert(r.usedMW == 6);
    }
    // ---- supply 0 ----
    {
        vector<AreaState> a = city(0, 0, 0, 0);
        Allocation r = s.allocate(a, 0);
        expectPowered(r, {}, 6);
        assert(r.usedMW == 0 && r.criticalShortfall);
    }
    // ---- supply above total demand ----
    {
        vector<AreaState> a = city(0, 0, 0, 0);
        Allocation r = s.allocate(a, 1000);
        expectPowered(r, {1, 2, 3, 4, 5}, 6);   // source (id 0, demand 0) never powered
        assert(r.usedMW == 45 && !r.criticalShortfall);
    }
    // ---- hospitals 8 MW (id 1) and 4 MW (id 2), supply 10 ----
    {
        vector<AreaState> a = { S(0, Priority::Industrial, 0), S(1, Priority::Critical, 8),
                                S(2, Priority::Critical, 4) };
        Allocation r = s.allocate(a, 10);
        expectPowered(r, {1}, 3);
        assert(r.criticalShortfall && r.usedMW == 8);
    }
    // ---- unreachable Essential area never powered ----
    {
        vector<AreaState> a = { S(0, Priority::Industrial, 0), S(1, Priority::Essential, 5, false) };
        Allocation r = s.allocate(a, 100);
        expectPowered(r, {}, 2);
        assert(r.usedMW == 0);
    }
    // ---- demand 0: never powered, uses no supply ----
    {
        vector<AreaState> a = { S(0, Priority::Industrial, 0), S(1, Priority::Essential, 0),
                                S(2, Priority::Residential, 4) };
        Allocation r = s.allocate(a, 10);
        expectPowered(r, {2}, 3);
        assert(r.usedMW == 4);
    }
    // ---- identical score and waiting: smaller id wins ----
    {
        vector<AreaState> a = { S(0, Priority::Industrial, 0), S(1, Priority::Residential, 5),
                                S(2, Priority::Residential, 5) };
        Allocation r = s.allocate(a, 5);
        expectPowered(r, {1}, 3);
    }
    // ---- Industrial waiting 6 (score 16) beats Essential waiting 0 (score 10) ----
    {
        vector<AreaState> a = { S(0, Priority::Industrial, 0), S(1, Priority::Essential, 5, true, 0),
                                S(2, Priority::Industrial, 5, true, 6) };
        assert(s.score(a[2]) == 16 && s.score(a[1]) == 10);
        Allocation r = s.allocate(a, 5);
        expectPowered(r, {2}, 3);
    }
    // ---- allocate has no side effects on its input ----
    {
        vector<AreaState> a = city(0, 1, 0, 2);
        vector<AreaState> copy = a;
        s.allocate(a, 30);
        for (size_t i = 0; i < a.size(); ++i)
            assert(a[i].hoursWaiting == copy[i].hoursWaiting && a[i].demandMW == copy[i].demandMW);
    }
    puts("test_scheduler: ALL PASSED");
    return 0;
#endif
}
