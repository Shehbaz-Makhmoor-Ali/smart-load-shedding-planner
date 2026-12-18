#include "records.h"
#include "csv_loader.h"
#include "merge_sort.h"
#include <fstream>

bool Records::loadAreas(const string& path, vector<Area>& out, string& error) {
    names_.clear();
    if (!CsvLoader::loadAreas(path, out, error)) return false;
    for (size_t i = 0; i < out.size(); i++) names_.insert(out[i].name, out[i].id);
    return true;
}

bool Records::loadLines(const string& path, int areaCount, vector<Line>& out, string& error) {
    return CsvLoader::loadLines(path, areaCount, out, error);
}

int Records::findArea(const string& name) const { return names_.find(name); }

void Records::addRecord(const HourRecord& r) { log_.insert(r); }

bool Records::getRecord(int hour, int areaId, HourRecord& out) const { return log_.find(hour, areaId, out); }

vector<HourRecord> Records::range(int fromHour, int toHour) const { return log_.range(fromHour, toHour); }

bool Records::saveUsageLog(const string& path) const {
    ofstream out(path);
    if (!out) return false;
    out << "hour,areaId,powered,reachable,demandMW\n";
    vector<HourRecord> all = log_.inOrder();             // already sorted by (hour, areaId)
    for (size_t i = 0; i < all.size(); i++)
        out << all[i].hour << ',' << all[i].areaId << ',' << (all[i].powered ? 1 : 0) << ','
            << (all[i].reachable ? 1 : 0) << ',' << all[i].demandMW << '\n';
    out.flush();
    return out.good();
}

vector<int> Records::rankByHoursOff(const vector<int>& hoursOffById) const {
    return MergeSort::rankDescending(hoursOffById);
}
