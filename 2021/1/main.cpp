// https://adventofcode.com/2021/day/1
#include <bits/stdc++.h>
using namespace std;

vector<int> parse(const string& data) {
    vector<int> nums;
    stringstream ss(data);
    int x;
    while (ss >> x) nums.push_back(x);
    return nums;
}

// space: O(n)
// time:  O(n)
auto p1(const string& data) {
    auto nums = parse(data);
    int count = 0;
    for (size_t i = 1; i < nums.size(); i++) if (nums[i] > nums[i-1]) count++;
    return count;
}

// space: O(n)
// time:  O(n)
auto p2(const string& data) {
    auto nums = parse(data);
    int count = 0;
    for (size_t i = 3; i < nums.size(); i++) if (nums[i] > nums[i-3]) count++;
    return count;
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
