#include "simulation.h"

#include <algorithm>
#include <cctype>
#include <utility>

bool Simulation::saveUsageLog() const {
    return records_.saveUsageLog("data/usage_log.csv");
}

Simulation::Simulation()
    : hour_(0), supplyMW_(120) {
    load("data/areas.csv", "data/lines.csv");
}

bool Simulation::load(const string& areasCsv, const string& linesCsv) {
    vector<Area> loadedAreas;
    vector<Line> loadedLines;
    string error;

    if (!records_.loadAreas(areasCsv, loadedAreas, error)) {
        lastError_ = error;
        return false;
    }

    if (!records_.loadLines(
            linesCsv, static_cast<int>(loadedAreas.size()),
            loadedLines, error)) {
        lastError_ = error;
        return false;
    }

    Grid newGrid;

    for (const Area& area : loadedAreas) {
        if (!newGrid.addArea(area)) {
            lastError_ = "Could not add area: " + area.name;
            return false;
        }
    }

    for (const Line& line : loadedLines) {
        if (!newGrid.addLine(line)) {
            lastError_ = "Could not add grid line.";
            return false;
        }
    }

    grid_ = std::move(newGrid);
    sourceAreas_ = std::move(loadedAreas);

    const size_t n = sourceAreas_.size();

    forced_.assign(n, 0);
    waiting_.assign(n, 0);
    hoursOff_.assign(n, 0);
    powered_.assign(n, false);
    reachable_.assign(n, false);

    hour_ = 0;
    actionStack_.clear();

    lastError_.clear();
    recalculatePower();
    return true;
}

int Simulation::findLineIndex(int fromId, int toId) const {
    const auto& allLines = grid_.lines();

    for (size_t i = 0; i < allLines.size(); ++i) {
        if ((allLines[i].from == fromId && allLines[i].to == toId) ||
            (allLines[i].from == toId && allLines[i].to == fromId)) {
            return static_cast<int>(i);
        }
    }

    return -1;
}

void Simulation::recalculatePower() {
    const size_t n = sourceAreas_.size();

    if (n == 0) return;

    reachable_ = grid_.computeReachable();

    vector<AreaState> states;
    states.reserve(n);

    for (size_t i = 0; i < n; ++i) {
        states.push_back({
            static_cast<int>(i),
            sourceAreas_[i].priority,
            sourceAreas_[i].demandMW,
            reachable_[i],
            waiting_[i]
        });
    }

    Allocation allocation = scheduler_.allocate(states, supplyMW_);
    powered_ = allocation.powered;

    if (powered_.size() < n) {
        powered_.resize(n, false);
    }

    // Source is always considered powered.
    powered_[0] = true;

    // Apply manual overrides after scheduler allocation.
    for (size_t i = 1; i < n; ++i) {
        if (!reachable_[i]) {
            powered_[i] = false;
        } else if (forced_[i] == 1) {
            powered_[i] = true;
        } else if (forced_[i] == 2) {
            powered_[i] = false;
        }
    }
}

void Simulation::setSupply(int megawatts) {
    megawatts = std::max(0, megawatts);

    if (megawatts == supplyMW_) return;

    actionStack_.push({
        ActionType::SetSupply, 0, 0, supplyMW_, megawatts
    });

    supplyMW_ = megawatts;
    recalculatePower();
}

void Simulation::step() {
    if (sourceAreas_.empty()) return;

    ++hour_;

    // Start a new simulated day at hour 25, 49, 73, etc.
    if (hour_ > 1 && (hour_ - 1) % 24 == 0) {
        for (size_t i = 0; i < hoursOff_.size(); ++i) {
            hoursOff_[i] = 0;
        }
    }

    recalculatePower();

    for (size_t i = 1; i < sourceAreas_.size(); ++i) {
        if (sourceAreas_[i].demandMW > 0 && !powered_[i]) {
            ++waiting_[i];
            ++hoursOff_[i];
        } else {
            waiting_[i] = 0;
        }

        records_.addRecord({
            hour_,
            static_cast<int>(i),
            powered_[i],
            reachable_[i],
            sourceAreas_[i].demandMW
        });
    }
    records_.saveUsageLog("data/usage_log.csv");
}

void Simulation::failLine(int fromId, int toId) {
    if (findLineIndex(fromId, toId) < 0) return;

    if (!grid_.setLineWorking(fromId, toId, false)) return;

    actionStack_.push({
        ActionType::FailLine, fromId, toId, 1, 0
    });

    if (!repairQueue_.contains(fromId, toId)) {
        repairQueue_.enqueue(fromId, toId);
    }

    recalculatePower();
}

void Simulation::repairNext() {
    int from = 0;
    int to = 0;

    while (repairQueue_.dequeue(from, to)) {
        const int index = findLineIndex(from, to);

        if (index < 0) continue;

        if (grid_.lines()[static_cast<size_t>(index)].working) {
            continue;
        }

        if (grid_.setLineWorking(from, to, true)) {
            actionStack_.push({
                ActionType::RepairLine, from, to, 0, 1
            });

            recalculatePower();
            return;
        }
    }
}

void Simulation::forcePower(int areaId, bool on) {
    if (areaId <= 0 ||
        static_cast<size_t>(areaId) >= forced_.size()) {
        return;
    }

    const int oldValue = forced_[static_cast<size_t>(areaId)];
    const int newValue = on ? 1 : 2;

    if (oldValue == newValue) return;

    actionStack_.push({
        ActionType::ForcePower,
        areaId, 0, oldValue, newValue
    });

    forced_[static_cast<size_t>(areaId)] = newValue;
    recalculatePower();
}

bool Simulation::undo() {
    Action action;

    if (!actionStack_.pop(action)) return false;

    switch (action.type) {
        case ActionType::SetSupply:
            supplyMW_ = action.oldValue;
            break;

        case ActionType::FailLine:
            grid_.setLineWorking(action.a, action.b, true);
            break;

        case ActionType::RepairLine:
            grid_.setLineWorking(action.a, action.b, false);
            repairQueue_.enqueue(action.a, action.b);
            break;

        case ActionType::ForcePower:
            if (action.a >= 0 &&
                static_cast<size_t>(action.a) < forced_.size()) {
                forced_[static_cast<size_t>(action.a)] =
                    action.oldValue;
            }
            break;
    }

    recalculatePower();
    return true;
}

int Simulation::hour() const {
    return hour_;
}

int Simulation::supplyMW() const {
    return supplyMW_;
}

vector<AreaView> Simulation::areas() const {
    vector<AreaView> result;
    result.reserve(sourceAreas_.size());

    for (size_t i = 0; i < sourceAreas_.size(); ++i) {
        const Area& a = sourceAreas_[i];

        result.push_back({
            a.id,
            a.name,
            a.priority,
            a.demandMW,
            i < powered_.size() && powered_[i],
            i < reachable_.size() && reachable_[i],
            i < hoursOff_.size() ? hoursOff_[i] : 0,
            a.x,
            a.y
        });
    }

    return result;
}

vector<AreaView> Simulation::rankByHoursOff() const {
    vector<AreaView> result = areas();

    vector<int> counts = hoursOff_;
    vector<int> rankedIds = records_.rankByHoursOff(counts);

    vector<AreaView> ranked;
    ranked.reserve(result.size());

    for (int id : rankedIds) {
        if (id <= 0) continue;

        for (const AreaView& area : result) {
            if (area.id == id) {
                ranked.push_back(area);
                break;
            }
        }
    }

    return ranked;
}

vector<LineView> Simulation::lines() const {
    vector<LineView> result;

    for (const Line& line : grid_.lines()) {
        result.push_back({
            line.from,
            line.to,
            line.working
        });
    }

    return result;
}

vector<LineView> Simulation::cheapestPlan() const {
    vector<LineView> result;

    for (const Line& line : grid_.cheapestPlan()) {
        result.push_back({
            line.from,
            line.to,
            line.working
        });
    }

    return result;
}

int Simulation::findArea(const string& name) const {
    auto normalize = [](string value) {
        transform(value.begin(), value.end(), value.begin(),
            [](unsigned char c) {
                return static_cast<char>(tolower(c));
            });
        return value;
    };

    const string target = normalize(name);

    for (const Area& area : sourceAreas_) {
        if (normalize(area.name) == target) {
            return area.id;
        }
    }

    return -1;
}





