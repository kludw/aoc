// https://adventofcode.com/2021/day/4
#include <bits/stdc++.h>
using namespace std;

struct Board {
    array<array<int, 5>, 5> nums{};
    array<array<bool, 5>, 5> marked{};
    bool won = false;
    bool mark(int n) {
        for (int r = 0; r < 5; r++) for (int c = 0; c < 5; c++) {
            if (nums[r][c] == n) marked[r][c] = true;
        }
        for (int i = 0; i < 5; i++) {
            bool row = true, col = true;
            for (int j = 0; j < 5; j++) { row = row && marked[i][j]; col = col && marked[j][i]; }
            if (row || col) return true;
        }
        return false;
    }
    int unmarked_sum() const {
        int s = 0;
        for (int r = 0; r < 5; r++) for (int c = 0; c < 5; c++)
            if (!marked[r][c]) s += nums[r][c];
        return s;
    }
};

pair<vector<int>, vector<Board>> parse(const string& data) {
    vector<int> draws;
    vector<Board> boards;
    vector<string> blocks;
    size_t pos = 0;
    while (pos < data.size()) {
        size_t end = data.find("\n\n", pos);
        if (end == string::npos) { blocks.push_back(data.substr(pos)); break; }
        blocks.push_back(data.substr(pos, end - pos));
        pos = end + 2;
    }
    {
        stringstream ss(blocks[0]);
        string n;
        while (getline(ss, n, ',')) draws.push_back(stoi(n));
    }
    for (size_t i = 1; i < blocks.size(); i++) {
        Board b;
        stringstream ss(blocks[i]);
        for (int r = 0; r < 5; r++) for (int c = 0; c < 5; c++) ss >> b.nums[r][c];
        boards.push_back(b);
    }
    return {draws, boards};
}

// space: O(b)
// time:  O(d*b)
auto p1(const string& data) {
    auto [draws, boards] = parse(data);
    for (int d : draws) {
        for (auto& b : boards) {
            if (b.mark(d)) return b.unmarked_sum() * d;
        }
    }
    return 0;
}

// space: O(b)
// time:  O(d*b)
auto p2(const string& data) {
    auto [draws, boards] = parse(data);
    int last = 0;
    int won_count = 0;
    int total = boards.size();
    for (int d : draws) {
        for (auto& b : boards) {
            if (b.won) continue;
            if (b.mark(d)) {
                b.won = true;
                won_count++;
                if (won_count == total) last = b.unmarked_sum() * d;
            }
        }
    }
    return last;
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
