// https://adventofcode.com/2021/day/12
#include <bits/stdc++.h>
using namespace std;

map<string, vector<string>> parse(const string& data) {
    map<string, vector<string>> g;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) {
        size_t dash = line.find('-');
        string a = line.substr(0, dash);
        string b = line.substr(dash + 1);
        g[a].push_back(b);
        g[b].push_back(a);
    }
    return g;
}

bool is_small(const string& s) { return islower(s[0]); }

int dfs(const string& cur, set<string>& visited, bool used_twice,
        const map<string, vector<string>>& g, bool allow_twice) {
    if (cur == "end") return 1;
    int total = 0;
    auto it = g.find(cur);
    if (it == g.end()) return 0;
    for (auto& nxt : it->second) {
        if (nxt == "start") continue;
        if (is_small(nxt) && visited.count(nxt)) {
            if (!allow_twice || used_twice) continue;
            total += dfs(nxt, visited, true, g, allow_twice);
        } else {
            bool inserted = false;
            if (is_small(nxt)) { visited.insert(nxt); inserted = true; }
            total += dfs(nxt, visited, used_twice, g, allow_twice);
            if (inserted) visited.erase(nxt);
        }
    }
    return total;
}

// space: O(V)
// time:  O(paths)
auto p1(const string& data) {
    auto g = parse(data);
    set<string> visited{"start"};
    return dfs("start", visited, true, g, false);
}

// space: O(V)
// time:  O(paths)
auto p2(const string& data) {
    auto g = parse(data);
    set<string> visited{"start"};
    return dfs("start", visited, false, g, true);
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
