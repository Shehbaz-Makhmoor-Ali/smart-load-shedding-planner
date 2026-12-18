#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include "csv_loader.h"

static const char* TMP = "tmp_test_file.csv";
static void writeFile(const string& text) { ofstream o(TMP); o << text; }

static bool areasFail(const string& text, const string& expectedPart) {
    writeFile(text);
    vector<Area> a; string err;
    bool ok = CsvLoader::loadAreas(TMP, a, err);
    if (ok || err.find(expectedPart) == string::npos) {
        cout << "FAILED areas case, expected '" << expectedPart << "', got ok=" << ok << " err='" << err << "'\n";
        return false;
    }
    cout << "  ok: " << err << "\n";
    return true;
}
static bool linesFail(const string& text, const string& expectedPart) {
    writeFile(text);
    vector<Line> l; string err;
    bool ok = CsvLoader::loadLines(TMP, 4, l, err);
    if (ok || err.find(expectedPart) == string::npos) {
        cout << "FAILED lines case, expected '" << expectedPart << "', got ok=" << ok << " err='" << err << "'\n";
        return false;
    }
    cout << "  ok: " << err << "\n";
    return true;
}

int main() {
    const string AH = "id,name,priority,demandMW,x,y\n";
    const string LH = "fromId,toId,buildCost,working\n";

    // the real sample files
    vector<Area> areas; vector<Line> lines; string err;
    assert(CsvLoader::loadAreas("data/areas.csv", areas, err));
    assert(areas.size() == 10 && areas[1].name == "City Hospital" && areas[1].priority == Priority::Critical);
    assert(areas[7].demandMW == 14 && areas[7].x == 580.0f && areas[7].y == 400.0f);
    assert(CsvLoader::loadLines("data/lines.csv", (int)areas.size(), lines, err));
    assert(lines.size() == 15 && lines[0].from == 0 && lines[0].to == 1 && lines[0].buildCost == 5 && lines[0].working);

    cout << "areas.csv rejections:\n";
    vector<Area> a; vector<Line> l;
    assert(!CsvLoader::loadAreas("no_such_file.csv", a, err)); assert(err.find("cannot open") != string::npos);
    assert(areasFail("", "empty"));
    assert(areasFail("\n\n", "empty"));
    assert(areasFail(AH, "no areas"));
    assert(areasFail("id,name,prio,demandMW,x,y\n0,A,Critical,0,1,1\n", "wrong header"));
    assert(areasFail(AH + "0,A,Critical,0,1\n", "expected 6 columns"));
    assert(areasFail(AH + "0,A,Critical,0,1,1\n1,B,Critical,abc,1,1\n", "row 3"));
    assert(areasFail(AH + "0,A,Critical,0,1,1\n1,B,Critical,5.5,1,1\n", "not a whole number"));
    assert(areasFail(AH + "0,A,Critical,0,1,1\n0,B,Critical,5,1,1\n", "duplicate id"));
    assert(areasFail(AH + "0,A,Critical,0,1,1\n2,B,Critical,5,1,1\n", "no gaps"));
    assert(areasFail(AH + "1,A,Critical,0,1,1\n", "no gaps"));
    assert(areasFail(AH + "0,A,Critical,-5,1,1\n", "negative demand"));
    assert(areasFail(AH + "0,A,Hospital,5,1,1\n", "unknown priority"));
    assert(areasFail(AH + "0,A,critical,5,1,1\n", "unknown priority"));       // case matters
    assert(areasFail(AH + "0,A,Critical,5,x,1\n", "x"));
    assert(areasFail(AH + "0,A,Critical,5,1,\n", "y"));
    assert(areasFail(AH + "0,,Critical,5,1,1\n", "name is empty"));
    assert(areasFail(AH + "0,A,Critical,5,1,1\n1,A,Critical,5,1,1\n", "duplicate name"));
    assert(areasFail(AH + "0,A B,C,Critical,5,1,1\n", "expected 6 columns"));  // a comma inside a name

    cout << "lines.csv rejections:\n";
    assert(!CsvLoader::loadLines("no_such_file.csv", 4, l, err));
    assert(linesFail("", "empty"));
    assert(linesFail("from,to,cost,ok\n", "wrong header"));
    assert(linesFail(LH + "0,1,5\n", "expected 4 columns"));
    assert(linesFail(LH + "0,9,5,1\n", "unknown area 9"));
    assert(linesFail(LH + "-1,2,5,1\n", "unknown area -1"));
    assert(linesFail(LH + "2,2,5,1\n", "to itself"));
    assert(linesFail(LH + "0,1,5,1\n1,0,7,1\n", "duplicate line"));          // reverse counts as duplicate
    assert(linesFail(LH + "0,1,5,1\n0,1,5,1\n", "duplicate line"));
    assert(linesFail(LH + "0,1,-5,1\n", "negative buildCost"));
    assert(linesFail(LH + "0,1,5,2\n", "working must be 0 or 1"));
    assert(linesFail(LH + "0,1,5,yes\n", "working must be 0 or 1"));
    assert(linesFail(LH + "0,x,5,1\n", "not a whole number"));
    writeFile(LH + "0,1,5,1\n");
    assert(!CsvLoader::loadLines(TMP, 0, l, err));                             // no areas loaded

    cout << "tolerated formats:\n";
    writeFile("id,name,priority,demandMW,x,y\r\n0, Plant ,Essential, 0 ,1.5,-2\r\n\r\n1,H,Critical,3,0,0\r\n\r\n");
    assert(CsvLoader::loadAreas(TMP, a, err));                                 // Windows line endings, spaces, blank lines
    assert(a.size() == 2 && a[0].name == "Plant" && a[0].x == 1.5f && a[0].y == -2.0f);
    writeFile(string("\xEF\xBB\xBF") + AH + "0,A,Essential,0,1,1\n");           // Excel byte-order mark
    assert(CsvLoader::loadAreas(TMP, a, err));
    writeFile(LH + "0,1,5,1\n1,2,4,0\n");                                       // header only lines file is also valid; here 2 lines
    assert(CsvLoader::loadLines(TMP, 4, l, err) && l.size() == 2 && !l[1].working);
    writeFile(LH);
    assert(CsvLoader::loadLines(TMP, 4, l, err) && l.empty());                  // a grid with no lines is legal

    remove(TMP);
    cout << "test_csv_loader: all passed\n";
}
