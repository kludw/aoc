// https://adventofcode.com/2021/day/8
#include <bits/stdc++.h>
using namespace std;

struct Entry {
    vector<string> patterns;
    vector<string> output;
};

vector<Entry> parse(const string& data) {
    vector<Entry> entries;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) {
        Entry e;
        size_t bar = line.find('|');
        stringstream lhs(line.substr(0, bar));
        stringstream rhs(line.substr(bar + 1));
        string w;
        while (lhs >> w) e.patterns.push_back(w);
        while (rhs >> w) e.output.push_back(w);
        entries.push_back(e);
    }
    return entries;
}

int to_mask(const string& s) {
    int m = 0;
    for (char c : s) m |= 1 << (c - 'a');
    return m;
}

// space: O(n)
// time:  O(n)
auto p1(const string& data) {
    auto entries = parse(data);
    int count = 0;
    for (auto& e : entries) {
        for (auto& w : e.output) {
            int len = w.size();
            if (len == 2 || len == 3 || len == 4 || len == 7) count++;
        }
    }
    return count;
}

// space: O(n)
// time:  O(n)
auto p2(const string& data) {
    auto entries = parse(data);
    long long total = 0;
    for (auto& e : entries) {
        vector<int> masks;
        for (auto& p : e.patterns) masks.push_back(to_mask(p));
        int digit[10] = {0};
        // unique lengths
        for (int m : masks) {
            int b = __builtin_popcount(m);
            if (b == 2) digit[1] = m;
            else if (b == 3) digit[7] = m;
            else if (b == 4) digit[4] = m;
            else if (b == 7) digit[8] = m;
        }
        // 6-segment: 0, 6, 9
        for (int m : masks) {
            if (__builtin_popcount(m) != 6) continue;
            if ((m & digit[1]) != digit[1]) digit[6] = m;
            else if ((m & digit[4]) == digit[4]) digit[9] = m;
            else digit[0] = m;
        }
        // 5-segment: 2, 3, 5
        for (int m : masks) {
            if (__builtin_popcount(m) != 5) continue;
            if ((m & digit[1]) == digit[1]) digit[3] = m;
            else if ((m & digit[6]) == m) digit[5] = m;
            else digit[2] = m;
        }
        // decode output
        int value = 0;
        for (auto& w : e.output) {
            int m = to_mask(w);
            for (int d = 0; d < 10; d++) {
                if (digit[d] == m) { value = value * 10 + d; break; }
            }
        }
        total += value;
    }
    return total;
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
