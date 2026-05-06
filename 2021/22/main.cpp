// https://adventofcode.com/2021/day/22
#include <bits/stdc++.h>
using namespace std;

struct Cube { int x1, x2, y1, y2, z1, z2; };
struct Step { bool on; Cube c; };

vector<Step> parse(const string& data) {
    vector<Step> out;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) {
        Step s;
        char op[4];
        sscanf(line.c_str(), "%3s x=%d..%d,y=%d..%d,z=%d..%d", op,
               &s.c.x1, &s.c.x2, &s.c.y1, &s.c.y2, &s.c.z1, &s.c.z2);
        s.on = (op[1] == 'n'); // "on" vs "off"
        out.push_back(s);
    }
    return out;
}

bool intersect(const Cube& a, const Cube& b, Cube& out) {
    out.x1 = max(a.x1, b.x1); out.x2 = min(a.x2, b.x2);
    out.y1 = max(a.y1, b.y1); out.y2 = min(a.y2, b.y2);
    out.z1 = max(a.z1, b.z1); out.z2 = min(a.z2, b.z2);
    return out.x1 <= out.x2 && out.y1 <= out.y2 && out.z1 <= out.z2;
}

long long volume(const Cube& c) {
    return (long long)(c.x2 - c.x1 + 1) * (c.y2 - c.y1 + 1) * (c.z2 - c.z1 + 1);
}

long long compute(const vector<Step>& steps) {
    vector<pair<Cube, int>> signed_cubes;
    for (auto& s : steps) {
        vector<pair<Cube, int>> additions;
        for (auto& [c, sg] : signed_cubes) {
            Cube inter;
            if (intersect(c, s.c, inter)) additions.push_back({inter, -sg});
        }
        for (auto& a : additions) signed_cubes.push_back(a);
        if (s.on) signed_cubes.push_back({s.c, 1});
    }
    long long total = 0;
    for (auto& [c, sg] : signed_cubes) total += sg * volume(c);
    return total;
}

// space: O(n^2)
// time:  O(n^2)
auto p1(const string& data) {
    auto steps = parse(data);
    vector<Step> filtered;
    for (auto& s : steps) {
        if (s.c.x1 < -50 || s.c.x2 > 50 || s.c.y1 < -50 || s.c.y2 > 50 || s.c.z1 < -50 || s.c.z2 > 50) continue;
        filtered.push_back(s);
    }
    return compute(filtered);
}

// space: O(n^2)
// time:  O(n^2)
auto p2(const string& data) {
    return compute(parse(data));
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
