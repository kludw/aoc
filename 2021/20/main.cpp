// https://adventofcode.com/2021/day/20
#include <bits/stdc++.h>
using namespace std;

struct Image {
    string algo;
    vector<vector<char>> grid;
    char bg = '.';
};

Image parse(const string& data) {
    Image im;
    stringstream ss(data);
    string line;
    getline(ss, im.algo);
    getline(ss, line); // blank
    while (getline(ss, line)) {
        vector<char> row(line.begin(), line.end());
        im.grid.push_back(row);
    }
    return im;
}

void step(Image& im) {
    int R = im.grid.size(), C = im.grid[0].size();
    int NR = R + 2, NC = C + 2;
    vector<vector<char>> next(NR, vector<char>(NC));
    auto get = [&](int r, int c) -> char {
        if (r < 0 || r >= R || c < 0 || c >= C) return im.bg;
        return im.grid[r][c];
    };
    for (int r = 0; r < NR; r++) for (int c = 0; c < NC; c++) {
        int idx = 0;
        for (int dr = -1; dr <= 1; dr++) for (int dc = -1; dc <= 1; dc++) {
            idx = idx * 2 + (get(r - 1 + dr, c - 1 + dc) == '#' ? 1 : 0);
        }
        next[r][c] = im.algo[idx];
    }
    im.grid = next;
    int bg_idx = (im.bg == '#') ? 511 : 0;
    im.bg = im.algo[bg_idx];
}

int count_lit(const Image& im) {
    int n = 0;
    for (auto& row : im.grid) for (char c : row) if (c == '#') n++;
    return n;
}

// space: O(R*C)
// time:  O(steps*R*C)
auto p1(const string& data) {
    auto im = parse(data);
    for (int i = 0; i < 2; i++) step(im);
    return count_lit(im);
}

// space: O(R*C)
// time:  O(steps*R*C)
auto p2(const string& data) {
    auto im = parse(data);
    for (int i = 0; i < 50; i++) step(im);
    return count_lit(im);
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
