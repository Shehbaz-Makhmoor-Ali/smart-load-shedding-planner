#include "simulation.h"

#include <cassert>
#include <iostream>
#include <vector>

namespace {

AreaView getArea(const Simulation& simulation, int id) {
    for (const AreaView& area : simulation.areas()) {
        if (area.id == id) return area;
    }
    assert(false && "Area ID not found");
    return {};
}

LineView getLine(const Simulation& simulation, int from, int to) {
    for (const LineView& line : simulation.lines()) {
        if ((line.fromId == from && line.toId == to) ||
            (line.fromId == to && line.toId == from)) {
            return line;
        }
    }
    assert(false && "Line not found");
    return {};
}

void testInitialization() {
    Simulation simulation;

    assert(simulation.hour() == 0);
    assert(simulation.supplyMW() == 120);

    assert(simulation.areas().size() == 10);
    assert(simulation.lines().size() == 15);

    for (const AreaView& area : simulation.areas()) {
        assert(area.reachable);
    }

    assert(getArea(simulation, 0).powered);
    assert(getArea(simulation, 0).hoursOffToday == 0);
}

void testAreaSearch() {
    Simulation simulation;

    assert(simulation.findArea("City Hospital") == 1);
    assert(simulation.findArea("city hospital") == 1);
    assert(simulation.findArea("Steel Mill") == 7);
    assert(simulation.findArea("Sector C") == 8);
    assert(simulation.findArea("Unknown Area") == -1);
}

void testPowerAllocation() {
    Simulation simulation;
    simulation.setSupply(35);
    simulation.step();

    assert(getArea(simulation, 1).powered);
    assert(getArea(simulation, 9).powered);
    assert(getArea(simulation, 2).powered);

    assert(getArea(simulation, 0).powered);
}

void testLineFailureAndRepair() {
    Simulation simulation;

    assert(getArea(simulation, 1).reachable);

    simulation.failLine(0, 1);
    simulation.failLine(1, 4);
    simulation.failLine(1, 2);

    assert(!getLine(simulation, 0, 1).working);
    assert(!getLine(simulation, 1, 4).working);
    assert(!getLine(simulation, 1, 2).working);
    assert(!getArea(simulation, 1).reachable);

    simulation.repairNext();

    assert(getLine(simulation, 0, 1).working);
    assert(getArea(simulation, 1).reachable);
}

void testUndoLineFailure() {
    Simulation simulation;

    simulation.failLine(0, 1);
    simulation.failLine(1, 4);
    simulation.failLine(1, 2);

    assert(!getArea(simulation, 1).reachable);

    assert(simulation.undo());

    assert(getLine(simulation, 1, 2).working);
    assert(getArea(simulation, 1).reachable);

    simulation.repairNext();

    assert(getLine(simulation, 1, 2).working);
}

void testSupplyChangeAndUndo() {
    Simulation simulation;

    assert(simulation.supplyMW() == 120);

    simulation.setSupply(200);
    assert(simulation.supplyMW() == 200);

    assert(simulation.undo());
    assert(simulation.supplyMW() == 120);

    assert(!simulation.undo());
}

void testForcePowerAndUndo() {
    Simulation simulation;

    simulation.setSupply(35);

    simulation.forcePower(1, false);
    simulation.step();

    assert(!getArea(simulation, 1).powered);

    assert(simulation.undo());

    simulation.step();
    assert(getArea(simulation, 1).powered);

    simulation.forcePower(7, true);
    simulation.step();

    assert(getArea(simulation, 7).powered);

    assert(simulation.undo());

    simulation.step();
    assert(!getArea(simulation, 7).powered);
}

void testHourlyOutageCounters() {
    Simulation simulation;

    simulation.setSupply(0);
    simulation.step();

    assert(simulation.hour() == 1);
    assert(getArea(simulation, 0).hoursOffToday == 0);

    for (int id = 1; id <= 9; ++id) {
        assert(getArea(simulation, id).hoursOffToday == 1);
    }

    simulation.step();

    for (int id = 1; id <= 9; ++id) {
        assert(getArea(simulation, id).hoursOffToday == 2);
    }
}

void testDailyCounterReset() {
    Simulation simulation;

    simulation.setSupply(0);

    for (int i = 0; i < 24; ++i) {
        simulation.step();
    }

    assert(simulation.hour() == 24);

    for (int id = 1; id <= 9; ++id) {
        assert(getArea(simulation, id).hoursOffToday == 24);
    }

    simulation.step();

    assert(simulation.hour() == 25);

    for (int id = 1; id <= 9; ++id) {
        assert(getArea(simulation, id).hoursOffToday == 1);
    }
}

void testOutageRanking() {
    Simulation simulation;

    simulation.setSupply(0);
    simulation.step();
    simulation.step();

    const auto ranking = simulation.rankByHoursOff();

    assert(ranking.size() == 9);

    for (int i = 1; i < static_cast<int>(ranking.size()); ++i) {
        assert(ranking[i - 1].hoursOffToday >=
               ranking[i].hoursOffToday);

        if (ranking[i - 1].hoursOffToday ==
            ranking[i].hoursOffToday) {
            assert(ranking[i - 1].id < ranking[i].id);
        }
    }

    assert(ranking.front().id == 1);
}

}

int main() {
    testInitialization();
    testAreaSearch();
    testPowerAllocation();
    testLineFailureAndRepair();
    testUndoLineFailure();
    testSupplyChangeAndUndo();
    testForcePowerAndUndo();
    testHourlyOutageCounters();
    testDailyCounterReset();
    testOutageRanking();

    std::cout << "All Simulation tests passed.\n";
    return 0;
}


