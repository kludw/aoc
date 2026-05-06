// https://adventofcode.com/2021/day/15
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

int dijkstra(const vector<vector<int>>& g) {
    int R = g.size(), C = g[0].size();
    vector<vector<int>> dist(R, vector<int>(C, INT_MAX));
    priority_queue<tuple<int,int,int>, vector<tuple<int,int,int>>, greater<>> pq;
    dist[0][0] = 0;
    pq.push({0, 0, 0});
    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    while (!pq.empty()) {
        auto [d, r, c] = pq.top(); pq.pop();
        if (d > dist[r][c]) continue;
        if (r == R - 1 && c == C - 1) return d;
        for (int k = 0; k < 4; k++) {
            int nr = r + dx[k], nc = c + dy[k];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            int nd = d + g[nr][nc];
            if (nd < dist[nr][nc]) {
                dist[nr][nc] = nd;
                pq.push({nd, nr, nc});
            }
        }
    }
    return -1;
}

// space: O(R*C)
// time:  O(R*C log R*C)
auto p1(const string& data) {
    return dijkstra(parse(data));
}

// space: O(R*C)
// time:  O(R*C log R*C)
auto p2(const string& data) {
    auto g = parse(data);
    int R = g.size(), C = g[0].size();
    vector<vector<int>> big(R * 5, vector<int>(C * 5));
    for (int tr = 0; tr < 5; tr++) for (int tc = 0; tc < 5; tc++)
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            int v = g[r][c] + tr + tc;
            if (v > 9) v -= 9;
            big[tr * R + r][tc * C + c] = v;
        }
    return dijkstra(big);
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
