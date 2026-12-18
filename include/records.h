#pragma once
#include "types.h"
#include "hour_record.h"
#include "hash_table.h"
#include "avl_tree.h"

class Records {
public:
    bool loadAreas(const string& path, vector<Area>& out, string& error);
    bool loadLines(const string& path, int areaCount, vector<Line>& out, string& error);
    int  findArea(const string& name) const;                            // hash table, -1 if absent
    void addRecord(const HourRecord& r);                                // AVL, key (hour, areaId)
    bool getRecord(int hour, int areaId, HourRecord& out) const;
    vector<HourRecord> range(int fromHour, int toHour) const;           // inclusive, sorted
    bool saveUsageLog(const string& path) const;                        // in-order walk -> CSV
    vector<int> rankByHoursOff(const vector<int>& hoursOffById) const;  // merge sort
    int  recordCount() const { return log_.size(); }
private:
    HashTable names_;
    AVLTree   log_;
};
