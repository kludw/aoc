// https://adventofcode.com/2021/day/3
#include <bits/stdc++.h>
using namespace std;

vector<string> parse(const string& data) {
    vector<string> lines;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) lines.push_back(line);
    return lines;
}

// space: O(n)
// time:  O(n*m)
auto p1(const string& data) {
    auto lines = parse(data);
    int width = lines[0].size();
    string gamma, epsilon;
    for (int i = 0; i < width; i++) {
        int ones = 0;
        for (auto& l : lines) if (l[i] == '1') ones++;
        gamma += (ones * 2 > (int)lines.size()) ? '1' : '0';
        epsilon += (ones * 2 > (int)lines.size()) ? '0' : '1';
    }
    return stoi(gamma, nullptr, 2) * stoi(epsilon, nullptr, 2);
}

int filter_rating(vector<string> lines, bool most) {
    int width = lines[0].size();
    for (int i = 0; i < width && lines.size() > 1; i++) {
        int ones = 0;
        for (auto& l : lines) if (l[i] == '1') ones++;
        char keep;
        if (most) keep = (ones * 2 >= (int)lines.size()) ? '1' : '0';
        else      keep = (ones * 2 >= (int)lines.size()) ? '0' : '1';
        vector<string> next;
        for (auto& l : lines) if (l[i] == keep) next.push_back(l);
        lines = next;
    }
    return stoi(lines[0], nullptr, 2);
}

// space: O(n)
// time:  O(n*m)
auto p2(const string& data) {
    auto lines = parse(data);
    return filter_rating(lines, true) * filter_rating(lines, false);
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
