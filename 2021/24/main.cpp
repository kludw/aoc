// https://adventofcode.com/2021/day/24
#include <bits/stdc++.h>
using namespace std;

struct Section { int A, B, C; };

vector<Section> parse(const string& data) {
    // Each section is 18 instructions; A is on line 5 ("div z A"),
    // B on line 6 ("add x B"), C on line 16 ("add y C").
    vector<string> lines;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) lines.push_back(line);
    vector<Section> out;
    for (int i = 0; i < (int)lines.size(); i += 18) {
        Section s;
        sscanf(lines[i + 4].c_str(), "div z %d", &s.A);
        sscanf(lines[i + 5].c_str(), "add x %d", &s.B);
        sscanf(lines[i + 15].c_str(), "add y %d", &s.C);
        out.push_back(s);
    }
    return out;
}

// Returns (max, min) model number.
pair<long long, long long> solve(const string& data) {
    auto secs = parse(data);
    int N = secs.size();
    // For each digit pair, derive constraint: w[i] = w[j] + diff (where diff = prev_C + cur_B).
    // Maximize: digits 1..9, set the larger to 9 and the other accordingly.
    vector<int> max_d(N, 0), min_d(N, 0);
    vector<pair<int,int>> stack; // (index, C)
    for (int i = 0; i < N; i++) {
        if (secs[i].A == 1) {
            stack.push_back({i, secs[i].C});
        } else {
            auto [j, prevC] = stack.back();
            stack.pop_back();
            int diff = prevC + secs[i].B; // w[i] = w[j] + diff
            // For max: maximize w[i] and w[j] both in [1,9]. If diff > 0, w[j] = 9 - diff, w[i] = 9. If diff < 0, w[i] = 9 + diff, w[j] = 9. If diff == 0, both 9.
            if (diff >= 0) { max_d[j] = 9 - diff; max_d[i] = 9; }
            else { max_d[j] = 9; max_d[i] = 9 + diff; }
            // For min: minimize. If diff > 0, w[j] = 1, w[i] = 1 + diff. If diff < 0, w[j] = 1 - diff, w[i] = 1. If diff == 0, both 1.
            if (diff >= 0) { min_d[j] = 1; min_d[i] = 1 + diff; }
            else { min_d[j] = 1 - diff; min_d[i] = 1; }
        }
    }
    long long mx = 0, mn = 0;
    for (int i = 0; i < N; i++) { mx = mx * 10 + max_d[i]; mn = mn * 10 + min_d[i]; }
    return {mx, mn};
}

// space: O(N)
// time:  O(N)
auto p1(const string& data) {
    return solve(data).first;
}

// space: O(N)
// time:  O(N)
auto p2(const string& data) {
    return solve(data).second;
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
