// https://adventofcode.com/2021/day/25
#include <bits/stdc++.h>
using namespace std;

vector<vector<char>> parse(const string& data) {
    vector<vector<char>> g;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) g.push_back(vector<char>(line.begin(), line.end()));
    return g;
}

// space: O(R*C)
// time:  O(steps*R*C)
auto p1(const string& data) {
    auto g = parse(data);
    int R = g.size(), C = g[0].size();
    for (int step = 1; ; step++) {
        bool moved = false;
        // East-facing herd.
        auto next = g;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (g[r][c] == '>' && g[r][(c + 1) % C] == '.') {
                next[r][c] = '.';
                next[r][(c + 1) % C] = '>';
                moved = true;
            }
        }
        g = next;
        // South-facing herd.
        auto next2 = g;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (g[r][c] == 'v' && g[(r + 1) % R][c] == '.') {
                next2[r][c] = '.';
                next2[(r + 1) % R][c] = 'v';
                moved = true;
            }
        }
        g = next2;
        if (!moved) return step;
    }
}

// Day 25 has no part 2.
auto p2(const string& data) { return 0; }

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
