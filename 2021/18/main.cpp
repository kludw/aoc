// https://adventofcode.com/2021/day/18
#include <bits/stdc++.h>
using namespace std;

using Snail = vector<pair<int,int>>; // (value, depth)

Snail to_snail(const string& s) {
    Snail r;
    int depth = 0;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == '[') depth++;
        else if (c == ']') depth--;
        else if (isdigit(c)) {
            int v = 0;
            while (i < s.size() && isdigit(s[i])) v = v * 10 + (s[i++] - '0');
            i--;
            r.push_back({v, depth});
        }
    }
    return r;
}

bool explode(Snail& s) {
    for (size_t i = 0; i + 1 < s.size(); i++) {
        if (s[i].second >= 5) {
            int l = s[i].first, r = s[i + 1].first;
            int d = s[i].second - 1;
            if (i > 0) s[i - 1].first += l;
            if (i + 2 < s.size()) s[i + 2].first += r;
            s.erase(s.begin() + i, s.begin() + i + 2);
            s.insert(s.begin() + i, {0, d});
            return true;
        }
    }
    return false;
}

bool split(Snail& s) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i].first >= 10) {
            int v = s[i].first;
            int d = s[i].second + 1;
            s.erase(s.begin() + i);
            s.insert(s.begin() + i, {(v + 1) / 2, d});
            s.insert(s.begin() + i, {v / 2, d});
            return true;
        }
    }
    return false;
}

void reduce(Snail& s) {
    while (true) {
        if (explode(s)) continue;
        if (split(s)) continue;
        break;
    }
}

Snail add(const Snail& a, const Snail& b) {
    Snail r = a;
    r.insert(r.end(), b.begin(), b.end());
    for (auto& p : r) p.second++;
    reduce(r);
    return r;
}

long long magnitude(Snail s) {
    while (s.size() > 1) {
        for (size_t i = 0; i + 1 < s.size(); i++) {
            if (s[i].second == s[i + 1].second) {
                long long m = 3LL * s[i].first + 2LL * s[i + 1].first;
                int d = s[i].second - 1;
                s.erase(s.begin() + i, s.begin() + i + 2);
                s.insert(s.begin() + i, {(int)m, d});
                break;
            }
        }
    }
    return s[0].first;
}

vector<Snail> parse(const string& data) {
    vector<Snail> out;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) if (!line.empty()) out.push_back(to_snail(line));
    return out;
}

// space: O(n)
// time:  O(n*L^2)
auto p1(const string& data) {
    auto nums = parse(data);
    Snail acc = nums[0];
    for (size_t i = 1; i < nums.size(); i++) acc = add(acc, nums[i]);
    return magnitude(acc);
}

// space: O(n)
// time:  O(n^2 * L^2)
auto p2(const string& data) {
    auto nums = parse(data);
    long long best = 0;
    for (size_t i = 0; i < nums.size(); i++)
        for (size_t j = 0; j < nums.size(); j++) {
            if (i == j) continue;
            best = max(best, magnitude(add(nums[i], nums[j])));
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
