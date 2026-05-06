// https://adventofcode.com/2021/day/21
#include <bits/stdc++.h>
using namespace std;

pair<int,int> parse(const string& data) {
    int a, b;
    sscanf(data.c_str(), "Player 1 starting position: %d Player 2 starting position: %d", &a, &b);
    return {a, b};
}

// space: O(1)
// time:  O(rolls)
auto p1(const string& data) {
    auto [p1, p2] = parse(data);
    int s1 = 0, s2 = 0, die = 1, rolls = 0;
    auto roll = [&]() { int r = die; die = die % 100 + 1; rolls++; return r; };
    while (true) {
        int m = roll() + roll() + roll();
        p1 = (p1 - 1 + m) % 10 + 1;
        s1 += p1;
        if (s1 >= 1000) return s2 * rolls;
        m = roll() + roll() + roll();
        p2 = (p2 - 1 + m) % 10 + 1;
        s2 += p2;
        if (s2 >= 1000) return s1 * rolls;
    }
}

// Multiplicities of 3 rolls (1-3 each): sum->count
const int FREQ[7] = {1, 3, 6, 7, 6, 3, 1}; // for sums 3-9

map<tuple<int,int,int,int>, pair<long long, long long>> memo;

// Returns (cur_wins, opp_wins) given it's "cur" player's turn.
pair<long long, long long> play(int cur_pos, int cur_score, int opp_pos, int opp_score) {
    auto key = make_tuple(cur_pos, cur_score, opp_pos, opp_score);
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;
    long long cw = 0, ow = 0;
    for (int s = 3; s <= 9; s++) {
        int np = (cur_pos - 1 + s) % 10 + 1;
        int ns = cur_score + np;
        long long mul = FREQ[s - 3];
        if (ns >= 21) {
            cw += mul;
        } else {
            auto [w_opp, w_cur] = play(opp_pos, opp_score, np, ns);
            cw += mul * w_cur;
            ow += mul * w_opp;
        }
    }
    return memo[key] = {cw, ow};
}

// space: O(states)
// time:  O(states)
auto p2(const string& data) {
    auto [p1, p2] = parse(data);
    memo.clear();
    auto [w1, w2] = play(p1, 0, p2, 0);
    return max(w1, w2);
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
