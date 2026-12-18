#include "csv_loader.h"
#include "hash_table.h"
#include <fstream>

string CsvLoader::trim(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) a++;
    while (b > a && (s[b-1] == ' ' || s[b-1] == '\t' || s[b-1] == '\r' || s[b-1] == '\n')) b--;
    return s.substr(a, b - a);
}

vector<string> CsvLoader::split(const string& line) {
    vector<string> cells;
    string cur;
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == ',') { cells.push_back(trim(cur)); cur.clear(); }
        else cur += line[i];
    }
    cells.push_back(trim(cur));
    return cells;
}

bool CsvLoader::parseInt(const string& s, int& out) {
    size_t i = 0;
    bool neg = false;
    if (i < s.size() && s[i] == '-') { neg = true; i++; }
    if (i >= s.size() || s.size() - i > 9) return false;      // no digits, or too long for int
    long v = 0;
    for (; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
        v = v * 10 + (s[i] - '0');
    }
    out = (int)(neg ? -v : v);
    return true;
}

bool CsvLoader::parseFloat(const string& s, float& out) {
    size_t i = 0; int digits = 0; bool dot = false;
    if (i < s.size() && s[i] == '-') i++;
    for (; i < s.size(); i++) {
        if (s[i] >= '0' && s[i] <= '9') digits++;
        else if (s[i] == '.' && !dot) dot = true;
        else return false;
    }
    if (digits == 0 || s.size() > 15) return false;
    out = stof(s);
    return true;
}

bool CsvLoader::parsePriority(const string& s, Priority& out) {
    if (s == "Critical")    { out = Priority::Critical;    return true; }
    if (s == "Essential")   { out = Priority::Essential;   return true; }
    if (s == "Residential") { out = Priority::Residential; return true; }
    if (s == "Industrial")  { out = Priority::Industrial;  return true; }
    return false;
}

string CsvLoader::where(const string& path, int row) {
    return path + ", row " + to_string(row) + ": ";
}

// Reads the file, checks the header, returns the non-blank data rows (with their real line numbers).
bool CsvLoader::readRows(const string& path, const vector<string>& header, vector<RawRow>& rows, string& error) {
    rows.clear();
    ifstream in(path);
    if (!in) { error = path + ": cannot open file (missing or no permission)"; return false; }
    string line;
    int row = 0;
    bool headerSeen = false;
    while (getline(in, line)) {
        row++;
        if (row == 1 && line.size() >= 3 && (unsigned char)line[0] == 0xEF
            && (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF)
            line = line.substr(3);                              // Excel's byte-order mark
        if (trim(line).empty()) continue;                       // blank lines are ignored
        vector<string> cells = split(line);
        if (!headerSeen) {
            headerSeen = true;
            if (cells != header) {
                string want;
                for (size_t i = 0; i < header.size(); i++) want += (i ? "," : "") + header[i];
                error = where(path, row) + "wrong header, expected \"" + want + "\"";
                return false;
            }
            continue;
        }
        if (cells.size() != header.size()) {
            error = where(path, row) + "expected " + to_string(header.size()) + " columns but found "
                    + to_string(cells.size());
            return false;
        }
        rows.push_back(RawRow{row, cells});
    }
    if (!headerSeen) { error = path + ": file is empty"; return false; }
    return true;
}

bool CsvLoader::loadAreas(const string& path, vector<Area>& out, string& error) {
    out.clear();
    vector<RawRow> rows;
    vector<string> header = {"id", "name", "priority", "demandMW", "x", "y"};
    if (!readRows(path, header, rows, error)) return false;
    if (rows.empty()) { error = path + ": no areas in file"; return false; }

    HashTable seenNames;
    vector<Area> result;
    for (size_t r = 0; r < rows.size(); r++) {
        const vector<string>& c = rows[r].cells;
        int row = rows[r].row;
        Area a;
        if (!parseInt(c[0], a.id)) { error = where(path, row) + "id \"" + c[0] + "\" is not a whole number"; return false; }
        if (a.id < (int)result.size()) { error = where(path, row) + "duplicate id " + c[0]; return false; }
        if (a.id != (int)result.size()) {
            error = where(path, row) + "ids must run 0..N-1 in order with no gaps; expected "
                    + to_string(result.size()) + " but found " + c[0];
            return false;
        }
        a.name = c[1];
        if (a.name.empty()) { error = where(path, row) + "name is empty"; return false; }
        if (!seenNames.insert(a.name, a.id)) { error = where(path, row) + "duplicate name \"" + a.name + "\""; return false; }
        if (!parsePriority(c[2], a.priority)) {
            error = where(path, row) + "unknown priority \"" + c[2] + "\" (use Critical, Essential, Residential or Industrial)";
            return false;
        }
        if (!parseInt(c[3], a.demandMW)) { error = where(path, row) + "demandMW \"" + c[3] + "\" is not a whole number"; return false; }
        if (a.demandMW < 0) { error = where(path, row) + "negative demand " + c[3]; return false; }
        if (!parseFloat(c[4], a.x)) { error = where(path, row) + "x \"" + c[4] + "\" is not a number"; return false; }
        if (!parseFloat(c[5], a.y)) { error = where(path, row) + "y \"" + c[5] + "\" is not a number"; return false; }
        result.push_back(a);
    }
    out = result;
    return true;
}

bool CsvLoader::loadLines(const string& path, int areaCount, vector<Line>& out, string& error) {
    out.clear();
    vector<RawRow> rows;
    vector<string> header = {"fromId", "toId", "buildCost", "working"};
    if (!readRows(path, header, rows, error)) return false;
    if (areaCount <= 0) { error = path + ": no areas loaded, cannot check lines"; return false; }

    HashTable seen;                       // key "min-max": (a,b) and (b,a) become the same key
    vector<Line> result;
    for (size_t r = 0; r < rows.size(); r++) {
        const vector<string>& c = rows[r].cells;
        int row = rows[r].row;
        Line l; int w;
        if (!parseInt(c[0], l.from)) { error = where(path, row) + "fromId \"" + c[0] + "\" is not a whole number"; return false; }
        if (!parseInt(c[1], l.to))   { error = where(path, row) + "toId \"" + c[1] + "\" is not a whole number"; return false; }
        if (l.from < 0 || l.from >= areaCount) { error = where(path, row) + "line names unknown area " + c[0]; return false; }
        if (l.to < 0 || l.to >= areaCount)     { error = where(path, row) + "line names unknown area " + c[1]; return false; }
        if (l.from == l.to) { error = where(path, row) + "line from area " + c[0] + " to itself"; return false; }
        if (!parseInt(c[2], l.buildCost)) { error = where(path, row) + "buildCost \"" + c[2] + "\" is not a whole number"; return false; }
        if (l.buildCost < 0) { error = where(path, row) + "negative buildCost " + c[2]; return false; }
        if (!parseInt(c[3], w) || (w != 0 && w != 1)) { error = where(path, row) + "working must be 0 or 1, found \"" + c[3] + "\""; return false; }
        l.working = (w == 1);
        int lo = l.from < l.to ? l.from : l.to, hi = l.from < l.to ? l.to : l.from;
        if (!seen.insert(to_string(lo) + "-" + to_string(hi), 1)) {
            error = where(path, row) + "duplicate line " + c[0] + "-" + c[1] + " (a line and its reverse are the same line)";
            return false;
        }
        result.push_back(l);
    }
    out = result;
    return true;
}
