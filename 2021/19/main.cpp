// https://adventofcode.com/2021/day/19
#include <bits/stdc++.h>
using namespace std;

struct V3 { int x, y, z; };
bool operator==(V3 a, V3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

struct V3Hash { size_t operator()(V3 v) const {
    return hash<long long>()(((long long)v.x << 42) ^ ((long long)v.y << 21) ^ v.z);
}};

V3 rotate(int i, V3 v) {
    int x = v.x, y = v.y, z = v.z;
    switch (i) {
        case 0: return {x, y, z};      case 1: return {x, -z, y};
        case 2: return {x, -y, -z};    case 3: return {x, z, -y};
        case 4: return {-x, -y, z};    case 5: return {-x, z, y};
        case 6: return {-x, y, -z};    case 7: return {-x, -z, -y};
        case 8: return {y, z, x};      case 9: return {y, -x, z};
        case 10: return {y, -z, -x};   case 11: return {y, x, -z};
        case 12: return {-y, x, z};    case 13: return {-y, -z, x};
        case 14: return {-y, -x, -z};  case 15: return {-y, z, -x};
        case 16: return {z, x, y};     case 17: return {z, -y, x};
        case 18: return {z, -x, -y};   case 19: return {z, y, -x};
        case 20: return {-z, y, x};    case 21: return {-z, -x, y};
        case 22: return {-z, -y, -x};  case 23: return {-z, x, -y};
    }
    return {};
}

vector<vector<V3>> parse(const string& data) {
    vector<vector<V3>> scanners;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) {
        if (line.find("scanner") != string::npos) {
            scanners.push_back({});
        } else if (!line.empty()) {
            V3 v;
            sscanf(line.c_str(), "%d,%d,%d", &v.x, &v.y, &v.z);
            scanners.back().push_back(v);
        }
    }
    return scanners;
}

// Try to align src against the placed beacons. If successful, return {true, offset, rotation}.
struct Align { bool ok; V3 offset; int rot; };
Align try_align(const unordered_set<V3, V3Hash>& placed, const vector<V3>& src) {
    for (int r = 0; r < 24; r++) {
        vector<V3> rotated(src.size());
        for (size_t i = 0; i < src.size(); i++) rotated[i] = rotate(r, src[i]);
        // Try every (placed_beacon - rotated_src_beacon) as candidate offset.
        unordered_map<long long, int> count;
        for (auto& a : placed) {
            for (auto& b : rotated) {
                long long key = ((long long)(a.x - b.x) + 100000) * 1000000000000LL
                              + ((long long)(a.y - b.y) + 100000) * 1000000LL
                              + ((long long)(a.z - b.z) + 100000);
                int c = ++count[key];
                if (c >= 12) {
                    return {true, {a.x - b.x, a.y - b.y, a.z - b.z}, r};
                }
            }
        }
    }
    return {false, {}, 0};
}

struct Solution {
    unordered_set<V3, V3Hash> beacons;
    vector<V3> positions;
};

Solution solve(const string& data) {
    auto scanners = parse(data);
    int N = scanners.size();
    vector<bool> placed(N, false);
    Solution sol;
    sol.beacons.insert(scanners[0].begin(), scanners[0].end());
    sol.positions.push_back({0, 0, 0});
    placed[0] = true;
    int placed_count = 1;
    while (placed_count < N) {
        bool found = false;
        for (int i = 0; i < N; i++) {
            if (placed[i]) continue;
            auto a = try_align(sol.beacons, scanners[i]);
            if (a.ok) {
                for (auto& v : scanners[i]) {
                    V3 r = rotate(a.rot, v);
                    sol.beacons.insert({r.x + a.offset.x, r.y + a.offset.y, r.z + a.offset.z});
                }
                sol.positions.push_back(a.offset);
                placed[i] = true;
                placed_count++;
                found = true;
                break;
            }
        }
        if (!found) break;
    }
    return sol;
}

// space: O(B)
// time:  O(N^2 * R * B^2)
auto p1(const string& data) {
    return (int)solve(data).beacons.size();
}

// space: O(B)
// time:  O(N^2 * R * B^2)
auto p2(const string& data) {
    auto sol = solve(data);
    int best = 0;
    for (size_t i = 0; i < sol.positions.size(); i++)
        for (size_t j = i + 1; j < sol.positions.size(); j++) {
            int d = abs(sol.positions[i].x - sol.positions[j].x)
                  + abs(sol.positions[i].y - sol.positions[j].y)
                  + abs(sol.positions[i].z - sol.positions[j].z);
            best = max(best, d);
        }
    return best;
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
