// https://adventofcode.com/2021/day/13
#include <bits/stdc++.h>
using namespace std;

struct Input {
    set<pair<int,int>> dots;
    vector<pair<char,int>> folds;
};

Input parse(const string& data) {
    Input in;
    stringstream ss(data);
    string line;
    bool folds_section = false;
    while (getline(ss, line)) {
        if (line.empty()) { folds_section = true; continue; }
        if (!folds_section) {
            int x, y;
            sscanf(line.c_str(), "%d,%d", &x, &y);
            in.dots.insert({x, y});
        } else {
            char axis;
            int v;
            sscanf(line.c_str(), "fold along %c=%d", &axis, &v);
            in.folds.push_back({axis, v});
        }
    }
    return in;
}

set<pair<int,int>> apply_fold(const set<pair<int,int>>& dots, char axis, int v) {
    set<pair<int,int>> out;
    for (auto [x, y] : dots) {
        if (axis == 'x' && x > v) x = 2 * v - x;
        if (axis == 'y' && y > v) y = 2 * v - y;
        out.insert({x, y});
    }
    return out;
}

// space: O(n)
// time:  O(n)
auto p1(const string& data) {
    auto in = parse(data);
    auto folded = apply_fold(in.dots, in.folds[0].first, in.folds[0].second);
    return (int)folded.size();
}

// space: O(n)
// time:  O(n*folds)
auto p2(const string& data) {
    auto in = parse(data);
    auto dots = in.dots;
    for (auto [a, v] : in.folds) dots = apply_fold(dots, a, v);
    int W = 0, H = 0;
    for (auto [x, y] : dots) { W = max(W, x + 1); H = max(H, y + 1); }
    string out = "\n";
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            out += dots.count({x, y}) ? '#' : ' ';
        }
        out += '\n';
    }
    return out;
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
