// https://adventofcode.com/2021/day/6
#include <bits/stdc++.h>
using namespace std;

vector<int> parse(const string& data) {
    vector<int> fish;
    stringstream ss(data);
    string n;
    while (getline(ss, n, ',')) fish.push_back(stoi(n));
    return fish;
}

long long simulate(const vector<int>& fish, int days) {
    array<long long, 9> counts{};
    for (int f : fish) counts[f]++;
    for (int d = 0; d < days; d++) {
        long long spawning = counts[0];
        for (int i = 0; i < 8; i++) counts[i] = counts[i + 1];
        counts[6] += spawning;
        counts[8] = spawning;
    }
    long long total = 0;
    for (long long c : counts) total += c;
    return total;
}

// space: O(1)
// time:  O(days)
auto p1(const string& data) {
    return simulate(parse(data), 80);
}

// space: O(1)
// time:  O(days)
auto p2(const string& data) {
    return simulate(parse(data), 256);
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
