// https://adventofcode.com/2021/day/2
#include <bits/stdc++.h>
using namespace std;

// space: O(1)
// time:  O(n)
auto p1(const string& data) {
    long h = 0, d = 0;
    stringstream ss(data);
    string op; int n;
    while (ss >> op >> n) {
        if (op == "forward") h += n;
        else if (op == "down") d += n;
        else d -= n;
    }
    return h * d;
}

// space: O(1)
// time:  O(n)
auto p2(const string& data) {
    long h = 0, d = 0, aim = 0;
    stringstream ss(data);
    string op; int n;
    while (ss >> op >> n) {
        if (op == "forward") { h += n; d += aim * n; }
        else if (op == "down") aim += n;
        else aim -= n;
    }
    return h * d;
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
