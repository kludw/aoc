// https://adventofcode.com/2021/day/7
#include <bits/stdc++.h>
using namespace std;

vector<int> parse(const string& data) {
    vector<int> v;
    stringstream ss(data);
    string n;
    while (getline(ss, n, ',')) v.push_back(stoi(n));
    return v;
}

// space: O(n)
// time:  O(n*range)
auto p1(const string& data) {
    auto crabs = parse(data);
    int lo = *min_element(crabs.begin(), crabs.end());
    int hi = *max_element(crabs.begin(), crabs.end());
    long long best = LLONG_MAX;
    for (int t = lo; t <= hi; t++) {
        long long cost = 0;
        for (int c : crabs) cost += abs(c - t);
        best = min(best, cost);
    }
    return best;
}

// space: O(n)
// time:  O(n*range)
auto p2(const string& data) {
    auto crabs = parse(data);
    int lo = *min_element(crabs.begin(), crabs.end());
    int hi = *max_element(crabs.begin(), crabs.end());
    long long best = LLONG_MAX;
    for (int t = lo; t <= hi; t++) {
        long long cost = 0;
        for (int c : crabs) {
            long long d = abs(c - t);
            cost += d * (d + 1) / 2;
        }
        best = min(best, cost);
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
