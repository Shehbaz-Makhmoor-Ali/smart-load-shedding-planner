#pragma once
#include "types.h"
// One row of the usage log. Key is (hour, areaId).
struct HourRecord {
    int  hour;      // 1, 2, 3 ... the hour that was just simulated
    int  areaId;    // 1..N-1 (the source is not recorded)
    bool powered;
    bool reachable;
    int  demandMW;
};
