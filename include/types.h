#pragma once
#include <string>
#include <vector>
using namespace std; // written ONCE, here

enum class Priority { Critical, Essential, Residential, Industrial };

struct Area {           // internal, loaded from areas.csv
    int id;             // 0 = power source; ids are 0..N-1 with no gaps
    string name;
    Priority priority;
    int demandMW;       // whole MW, >= 0 (the source has 0)
    float x, y;         // map position
};

struct Line {           // internal, loaded from lines.csv
    int from, to;       // undirected: (a,b) is the same line as (b,a)
    int buildCost;
    bool working;
};
