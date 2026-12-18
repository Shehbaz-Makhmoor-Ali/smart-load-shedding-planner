#pragma once
#include "types.h"
// Reads and validates areas.csv / lines.csv. On failure: returns false and 'error' names the file and row
// (row 1 = header line). The program must not start on bad data.
class CsvLoader {
public:
    static bool loadAreas(const string& path, vector<Area>& out, string& error);
    static bool loadLines(const string& path, int areaCount, vector<Line>& out, string& error);
private:
    struct RawRow { int row; vector<string> cells; };
    static bool readRows(const string& path, const vector<string>& header, vector<RawRow>& rows, string& error);
    static vector<string> split(const string& line);
    static string trim(const string& s);
    static bool parseInt(const string& s, int& out);
    static bool parseFloat(const string& s, float& out);
    static bool parsePriority(const string& s, Priority& out);
    static string where(const string& path, int row);
};
