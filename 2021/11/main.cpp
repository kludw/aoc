// https://adventofcode.com/2021/day/11
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> parse(const string& data) {
    vector<vector<int>> g;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) {
        vector<int> row;
        for (char c : line) row.push_back(c - '0');
        g.push_back(row);
    }
    return g;
}

// Performs one step; returns number of flashes.
int step(vector<vector<int>>& g) {
    int R = g.size(), C = g[0].size();
    for (auto& r : g) for (auto& v : r) v++;
    vector<vector<bool>> flashed(R, vector<bool>(C, false));
    bool changed = true;
    while (changed) {
        changed = false;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (g[r][c] > 9 && !flashed[r][c]) {
                flashed[r][c] = true;
                changed = true;
                for (int dr = -1; dr <= 1; dr++) for (int dc = -1; dc <= 1; dc++) {
                    if (dr == 0 && dc == 0) continue;
                    int nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                    g[nr][nc]++;
                }
            }
        }
    }
    int count = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        if (flashed[r][c]) { g[r][c] = 0; count++; }
    }
    return count;
}

// space: O(R*C)
// time:  O(steps*R*C)
auto p1(const string& data) {
    auto g = parse(data);
    int total = 0;
    for (int i = 0; i < 100; i++) total += step(g);
    return total;
}

// space: O(R*C)
// time:  O(steps*R*C)
auto p2(const string& data) {
    auto g = parse(data);
    int N = g.size() * g[0].size();
    for (int i = 1; ; i++) {
        if (step(g) == N) return i;
    }
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
