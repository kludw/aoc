// https://adventofcode.com/2021/day/10
#include <bits/stdc++.h>
using namespace std;

char match(char c) {
    switch (c) {
        case '(': return ')';
        case '[': return ']';
        case '{': return '}';
        case '<': return '>';
    }
    return 0;
}

// Returns: pair<illegal_char, remaining_stack>. illegal_char == 0 if not corrupted.
pair<char, string> check(const string& line) {
    string stack;
    for (char c : line) {
        if (c == '(' || c == '[' || c == '{' || c == '<') {
            stack.push_back(c);
        } else {
            if (stack.empty() || match(stack.back()) != c) return {c, ""};
            stack.pop_back();
        }
    }
    return {0, stack};
}

vector<string> parse(const string& data) {
    vector<string> lines;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) lines.push_back(line);
    return lines;
}

// space: O(n)
// time:  O(n)
auto p1(const string& data) {
    map<char, int> score = {{')', 3}, {']', 57}, {'}', 1197}, {'>', 25137}};
    long long total = 0;
    for (auto& line : parse(data)) {
        auto [illegal, _] = check(line);
        if (illegal) total += score[illegal];
    }
    return total;
}

// space: O(n)
// time:  O(n log n)
auto p2(const string& data) {
    map<char, int> score = {{'(', 1}, {'[', 2}, {'{', 3}, {'<', 4}};
    vector<long long> scores;
    for (auto& line : parse(data)) {
        auto [illegal, stack] = check(line);
        if (illegal) continue;
        long long s = 0;
        for (auto it = stack.rbegin(); it != stack.rend(); ++it) {
            s = s * 5 + score[*it];
        }
        scores.push_back(s);
    }
    sort(scores.begin(), scores.end());
    return scores[scores.size() / 2];
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
