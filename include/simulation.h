#pragma once

#include <string>
#include <vector>
#include "types.h"
#include "action_stack.h"
#include "grid.h"
#include "scheduler.h"
#include "records.h"

struct AreaView {
    int id;
    string name;
    Priority priority;
    int demandMW;
    bool powered;
    bool reachable;
    int hoursOffToday;
    float x;
    float y;
};

struct LineView {
    int fromId;
    int toId;
    bool working;
};

class Simulation {
public:
    Simulation();

    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;

    bool load(const string& areasCsv, const string& linesCsv);

    void setSupply(int megawatts);
    void step();
    void failLine(int fromId, int toId);
    void repairNext();
    void forcePower(int areaId, bool on);
    bool undo();

    int hour() const;
    int supplyMW() const;

    vector<AreaView> areas() const;
    vector<AreaView> rankByHoursOff() const;
    vector<LineView> cheapestPlan() const;
    vector<LineView> lines() const;

    int findArea(const string& name) const;
    bool saveUsageLog() const;

private:
    Grid grid_;
    Scheduler scheduler_;
    Records records_;
    ActionStack actionStack_;
    RepairQueue repairQueue_;

    vector<Area> sourceAreas_;
    vector<int> forced_;
    vector<int> waiting_;
    vector<int> hoursOff_;
    vector<bool> powered_;
    vector<bool> reachable_;

    int hour_;
    int supplyMW_;
    string lastError_;

    void recalculatePower();
    int findLineIndex(int fromId, int toId) const;
};

