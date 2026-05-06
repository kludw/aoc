// https://adventofcode.com/2021/day/14
#include <bits/stdc++.h>
using namespace std;

struct Input {
    string tmpl;
    map<string, char> rules;
};

Input parse(const string& data) {
    Input in;
    stringstream ss(data);
    string line;
    getline(ss, in.tmpl);
    getline(ss, line); // blank
    while (getline(ss, line)) {
        in.rules[line.substr(0, 2)] = line[6];
    }
    return in;
}

long long simulate(const Input& in, int steps) {
    map<string, long long> pairs;
    for (size_t i = 0; i + 1 < in.tmpl.size(); i++) {
        pairs[in.tmpl.substr(i, 2)]++;
    }
    for (int s = 0; s < steps; s++) {
        map<string, long long> next;
        for (auto& [p, c] : pairs) {
            auto it = in.rules.find(p);
            if (it != in.rules.end()) {
                char m = it->second;
                next[string{p[0], m}] += c;
                next[string{m, p[1]}] += c;
            } else {
                next[p] += c;
            }
        }
        pairs = next;
    }
    map<char, long long> counts;
    for (auto& [p, c] : pairs) counts[p[0]] += c;
    counts[in.tmpl.back()]++;
    long long mn = LLONG_MAX, mx = 0;
    for (auto& [_, c] : counts) { mn = min(mn, c); mx = max(mx, c); }
    return mx - mn;
}

// space: O(P)
// time:  O(steps*P)
auto p1(const string& data) { return simulate(parse(data), 10); }

// space: O(P)
// time:  O(steps*P)
auto p2(const string& data) { return simulate(parse(data), 40); }

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
