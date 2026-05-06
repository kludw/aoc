// https://adventofcode.com/2021/day/17
#include <bits/stdc++.h>
using namespace std;

struct Target { int x1, x2, y1, y2; };

Target parse(const string& data) {
    Target t;
    sscanf(data.c_str(), "target area: x=%d..%d, y=%d..%d", &t.x1, &t.x2, &t.y1, &t.y2);
    return t;
}

// Simulate one launch; returns max y reached, or INT_MIN if it misses.
int simulate(int vx, int vy, const Target& t) {
    int x = 0, y = 0, peak = 0;
    while (y >= t.y1 && (vx > 0 ? x <= t.x2 : true)) {
        x += vx; y += vy;
        peak = max(peak, y);
        if (vx > 0) vx--; else if (vx < 0) vx++;
        vy--;
        if (x >= t.x1 && x <= t.x2 && y >= t.y1 && y <= t.y2) return peak;
    }
    return INT_MIN;
}

// space: O(1)
// time:  O(range)
auto p1(const string& data) {
    auto t = parse(data);
    int best = 0;
    for (int vx = 0; vx <= t.x2; vx++)
        for (int vy = t.y1; vy <= -t.y1; vy++) {
            int p = simulate(vx, vy, t);
            if (p != INT_MIN) best = max(best, p);
        }
    return best;
}

// space: O(1)
// time:  O(range)
auto p2(const string& data) {
    auto t = parse(data);
    int count = 0;
    for (int vx = 0; vx <= t.x2; vx++)
        for (int vy = t.y1; vy <= -t.y1; vy++) {
            if (simulate(vx, vy, t) != INT_MIN) count++;
        }
    return count;
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
