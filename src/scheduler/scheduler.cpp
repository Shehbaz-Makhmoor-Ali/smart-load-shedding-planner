#include "scheduler.h"

// ---- all the tunable rules live here, in one place ----
const int  WEIGHT_ESSENTIAL   = 10;
const int  WEIGHT_RESIDENTIAL = 6;
const int  WEIGHT_INDUSTRIAL  = 4;
const int  WAIT_BONUS         = 2;     // score gained per hour of waiting
#ifdef SCHED_STOP_RULE                  // build flag so tests can exercise both rules
const bool SKIP_IF_NO_FIT     = false;
#else
const bool SKIP_IF_NO_FIT     = true;  // false = stop at the first area that does not fit
#endif

// score = weight(priority) + WAIT_BONUS * hoursWaiting.
// Critical areas never use the score (served first, in id order), so they get weight 0.
int Scheduler::score(const AreaState& a) const {
    int weight = 0;
    switch (a.priority) {
        case Priority::Essential:   weight = WEIGHT_ESSENTIAL;   break;
        case Priority::Residential: weight = WEIGHT_RESIDENTIAL; break;
        case Priority::Industrial:  weight = WEIGHT_INDUSTRIAL;  break;
        case Priority::Critical:    weight = 0;                  break;
    }
    return weight + WAIT_BONUS * a.hoursWaiting;
}

Allocation Scheduler::allocate(const vector<AreaState>& areas, int supplyMW) const {
    Allocation result;
    result.powered.assign(areas.size(), false);
    result.criticalShortfall = false;
    int remaining = supplyMW;

    // PHASE 1: critical areas first, in id order, no ranking.
    for (const AreaState& a : areas) {
        if (a.priority == Priority::Critical && a.reachable && a.demandMW > 0) {
            if (a.demandMW <= remaining) {
                result.powered[a.id] = true;
                remaining -= a.demandMW;
            } else {
                result.criticalShortfall = true;     // leave it off, carry on
            }
        }
    }

    // PHASE 2: everyone else, ranked by a max-heap rebuilt this hour.
    vector<HeapItem> items;
    for (const AreaState& a : areas) {
        if (a.id == 0 || a.priority == Priority::Critical ||
            !a.reachable || a.demandMW == 0) continue;
        items.push_back(HeapItem{score(a), a.hoursWaiting, a.id});
    }
    MaxHeap heap = MaxHeap::build(items);

    HeapItem item;
    while (!heap.empty() && remaining > 0) {
        heap.pop(item);
        int d = areas[item.areaId].demandMW;
        if (d <= remaining) {
            result.powered[item.areaId] = true;
            remaining -= d;
        } else if (!SKIP_IF_NO_FIT) {
            break;                                   // "stop" rule
        }                                            // otherwise skip, try the next
    }

    result.usedMW = supplyMW - remaining;
    return result;
}
