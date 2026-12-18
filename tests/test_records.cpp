#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include "records.h"

int main() {
    Records rec;
    vector<Area> areas; vector<Line> lines; string err;

    // load the sample grid: CSV loader + hash table
    assert(rec.loadAreas("data/areas.csv", areas, err));
    assert(rec.loadLines("data/lines.csv", (int)areas.size(), lines, err));
    assert(rec.findArea("City Hospital") == 1);
    assert(rec.findArea("Steel Mill") == 7);
    assert(rec.findArea("Power Plant") == 0);
    assert(rec.findArea("Nowhere") == -1);
    for (size_t i = 0; i < areas.size(); i++) assert(rec.findArea(areas[i].name) == areas[i].id);

    // a failed load must not leave stale names behind
    assert(!rec.loadAreas("no_such_file.csv", areas, err));
    assert(rec.findArea("City Hospital") == -1);
    assert(rec.loadAreas("data/areas.csv", areas, err));   // reload for the rest

    // log 5 hours at 50 MW using the verified pattern (odd hours: 6,7 off; even hours: 3,4,5,8 off)
    int demand[10] = {0, 10, 6, 8, 9, 7, 12, 14, 6, 4};
    for (int h = 1; h <= 5; h++)
        for (int id = 1; id <= 9; id++) {
            bool off = (h % 2 == 1) ? (id == 6 || id == 7) : (id == 3 || id == 4 || id == 5 || id == 8);
            rec.addRecord(HourRecord{h, id, !off, true, demand[id]});
        }
    assert(rec.recordCount() == 45);

    HourRecord r;
    assert(rec.getRecord(1, 6, r) && !r.powered && r.demandMW == 12);
    assert(rec.getRecord(2, 6, r) && r.powered);
    assert(!rec.getRecord(6, 1, r));                // hour not simulated yet
    assert(!rec.getRecord(1, 0, r));                // the source is never recorded

    vector<HourRecord> h2to3 = rec.range(2, 3);
    assert(h2to3.size() == 18 && h2to3[0].hour == 2 && h2to3[0].areaId == 1 && h2to3[17].hour == 3 && h2to3[17].areaId == 9);

    // rankByHoursOff with the verified values: ids 6 7 3 4 5 8 1 2 9 (id 0 is dropped by Simulation)
    vector<int> hoursOff = {0, 0, 0, 2, 2, 2, 3, 3, 2, 0};
    vector<int> order = rec.rankByHoursOff(hoursOff);
    vector<int> expected = {6, 7, 3, 4, 5, 8, 0, 1, 2, 9};
    assert(order == expected);

    // save and read back
    assert(rec.saveUsageLog("tmp_usage_log.csv"));
    ifstream in("tmp_usage_log.csv");
    string line; int n = 0; string first, second, last;
    while (getline(in, line)) { if (n == 0) first = line; if (n == 1) second = line; last = line; n++; }
    assert(n == 46);                                         // header + 45 rows
    assert(first == "hour,areaId,powered,reachable,demandMW");
    assert(second == "1,1,1,1,10");
    assert(last == "5,9,1,1,4");
    in.close();
    assert(!rec.saveUsageLog("no_such_folder/log.csv"));      // unwritable path reports failure
    remove("tmp_usage_log.csv");

    cout << "test_records: all passed\n";
}
