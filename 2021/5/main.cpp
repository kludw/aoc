// https://adventofcode.com/2021/day/5
#include <bits/stdc++.h>
using namespace std;

struct Line { int x1, y1, x2, y2; };

vector<Line> parse(const string& data) {
    vector<Line> lines;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) {
        Line L;
        sscanf(line.c_str(), "%d,%d -> %d,%d", &L.x1, &L.y1, &L.x2, &L.y2);
        lines.push_back(L);
    }
    return lines;
}

int count_overlaps(const vector<Line>& lines, bool diag) {
    map<pair<int, int>, int> grid;
    for (auto& l : lines) {
        int dx = (l.x2 > l.x1) - (l.x2 < l.x1);
        int dy = (l.y2 > l.y1) - (l.y2 < l.y1);
        if (!diag && dx != 0 && dy != 0) continue;
        int x = l.x1, y = l.y1;
        while (true) {
            grid[{x, y}]++;
            if (x == l.x2 && y == l.y2) break;
            x += dx; y += dy;
        }
    }
    int count = 0;
    for (auto& [_, v] : grid) if (v >= 2) count++;
    return count;
}

// space: O(grid)
// time:  O(n*L)
auto p1(const string& data) {
    return count_overlaps(parse(data), false);
}

// space: O(grid)
// time:  O(n*L)
auto p2(const string& data) {
    return count_overlaps(parse(data), true);
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
