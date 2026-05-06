// https://adventofcode.com/2021/day/9
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> parse(const string& data) {
    vector<vector<int>> grid;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) {
        vector<int> row;
        for (char c : line) row.push_back(c - '0');
        grid.push_back(row);
    }
    return grid;
}

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

vector<pair<int,int>> low_points(const vector<vector<int>>& g) {
    int R = g.size(), C = g[0].size();
    vector<pair<int,int>> lows;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        bool ok = true;
        for (int d = 0; d < 4; d++) {
            int nr = r + dx[d], nc = c + dy[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (g[nr][nc] <= g[r][c]) { ok = false; break; }
        }
        if (ok) lows.push_back({r, c});
    }
    return lows;
}

// space: O(R*C)
// time:  O(R*C)
auto p1(const string& data) {
    auto g = parse(data);
    int sum = 0;
    for (auto [r, c] : low_points(g)) sum += g[r][c] + 1;
    return sum;
}

// space: O(R*C)
// time:  O(R*C)
auto p2(const string& data) {
    auto g = parse(data);
    int R = g.size(), C = g[0].size();
    vector<vector<bool>> seen(R, vector<bool>(C, false));
    vector<int> sizes;
    for (auto [sr, sc] : low_points(g)) {
        int sz = 0;
        queue<pair<int,int>> q;
        q.push({sr, sc});
        seen[sr][sc] = true;
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            sz++;
            for (int d = 0; d < 4; d++) {
                int nr = r + dx[d], nc = c + dy[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                if (seen[nr][nc] || g[nr][nc] == 9) continue;
                seen[nr][nc] = true;
                q.push({nr, nc});
            }
        }
        sizes.push_back(sz);
    }
    sort(sizes.rbegin(), sizes.rend());
    return sizes[0] * sizes[1] * sizes[2];
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
