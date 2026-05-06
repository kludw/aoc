// https://adventofcode.com/2021/day/23
#include <bits/stdc++.h>
using namespace std;

// State string: 7 hallway chars + 4*D room chars (room 0 top, room 0 next, ..., room 3 deepest).
// '.' = empty, 'A'/'B'/'C'/'D' = amphipod.
// Hallway hex positions: 0,1,3,5,7,9,10.
// Room i is above hex pos 2+2i.

int HALL_POS[7] = {0, 1, 3, 5, 7, 9, 10};
int COST[4] = {1, 10, 100, 1000};

int hall_idx_to_pos(int i) { return HALL_POS[i]; }
int room_to_pos(int r) { return 2 + 2 * r; }

bool path_clear(const string& s, int from_hidx, int to_hidx, bool include_from = false) {
    // Check hallway positions strictly between (or including from depending on flag).
    int lo = min(from_hidx, to_hidx);
    int hi = max(from_hidx, to_hidx);
    int start = include_from ? lo : lo + 1;
    int end = include_from ? hi : hi - 1;
    // We need to check all hallway slots whose hex pos is strictly between (or include from)
    // along the path. Convert to actual hex.
    int from_pos = HALL_POS[from_hidx], to_pos = HALL_POS[to_hidx];
    int p_lo = min(from_pos, to_pos), p_hi = max(from_pos, to_pos);
    if (!include_from) {
        if (from_pos < to_pos) p_lo = from_pos + 1;
        else p_hi = from_pos - 1;
    }
    for (int i = 0; i < 7; i++) {
        if (HALL_POS[i] >= p_lo && HALL_POS[i] <= p_hi && s[i] != '.') return false;
    }
    return true;
}

// Check if hallway between hex positions [a, b] (inclusive) excluding "exclude" hidx is empty.
bool hallway_clear_between(const string& s, int hex_a, int hex_b, int exclude_hidx) {
    int p_lo = min(hex_a, hex_b), p_hi = max(hex_a, hex_b);
    for (int i = 0; i < 7; i++) {
        if (i == exclude_hidx) continue;
        if (HALL_POS[i] >= p_lo && HALL_POS[i] <= p_hi && s[i] != '.') return false;
    }
    return true;
}

int target_room(char c) { return c - 'A'; }

long long solve(const string& start, int D) {
    // Goal: hallway empty, each room contains only its own letter.
    string goal(7, '.');
    for (int r = 0; r < 4; r++) for (int d = 0; d < D; d++) goal += ('A' + r);

    priority_queue<pair<long long, string>, vector<pair<long long, string>>, greater<>> pq;
    unordered_map<string, long long> dist;
    pq.push({0, start});
    dist[start] = 0;

    while (!pq.empty()) {
        auto [cost, s] = pq.top(); pq.pop();
        if (s == goal) return cost;
        if (cost > dist[s]) continue;

        auto try_push = [&](const string& ns, long long nc) {
            auto it = dist.find(ns);
            if (it == dist.end() || nc < it->second) {
                dist[ns] = nc;
                pq.push({nc, ns});
            }
        };

        // Move from hallway to room.
        for (int h = 0; h < 7; h++) {
            char c = s[h];
            if (c == '.') continue;
            int target = target_room(c);
            // Room must contain only matching or empty.
            int room_offset = 7 + target * D;
            bool ok = true;
            int top_empty = -1; // deepest empty index
            for (int d = 0; d < D; d++) {
                if (s[room_offset + d] == '.') top_empty = d;
                else if (s[room_offset + d] != c) { ok = false; break; }
            }
            if (!ok || top_empty < 0) continue;
            // Check hallway clear from h to room entrance.
            int entrance = room_to_pos(target);
            int from_pos = HALL_POS[h];
            // Check all hallway slots strictly between from_pos and entrance.
            int p_lo = min(from_pos, entrance), p_hi = max(from_pos, entrance);
            bool clear = true;
            for (int i = 0; i < 7; i++) {
                if (i == h) continue;
                if (HALL_POS[i] >= p_lo && HALL_POS[i] <= p_hi && s[i] != '.') { clear = false; break; }
            }
            if (!clear) continue;
            int steps = abs(from_pos - entrance) + (top_empty + 1);
            long long add = (long long)steps * COST[c - 'A'];
            string ns = s;
            ns[h] = '.';
            ns[room_offset + top_empty] = c;
            try_push(ns, cost + add);
        }

        // Move from room to hallway.
        for (int r = 0; r < 4; r++) {
            int room_offset = 7 + r * D;
            // Find topmost amphipod.
            int top = -1;
            for (int d = 0; d < D; d++) {
                if (s[room_offset + d] != '.') { top = d; break; }
            }
            if (top < 0) continue;
            char c = s[room_offset + top];
            // If the amphipod is "settled" (in target room and all below same), don't move.
            if (target_room(c) == r) {
                bool settled = true;
                for (int d = top; d < D; d++) {
                    if (s[room_offset + d] != c) { settled = false; break; }
                }
                if (settled) continue;
            }
            int entrance = room_to_pos(r);
            // Try each hallway slot.
            for (int h = 0; h < 7; h++) {
                if (s[h] != '.') continue;
                int to_pos = HALL_POS[h];
                int p_lo = min(to_pos, entrance), p_hi = max(to_pos, entrance);
                bool clear = true;
                for (int i = 0; i < 7; i++) {
                    if (i == h) continue;
                    if (HALL_POS[i] >= p_lo && HALL_POS[i] <= p_hi && s[i] != '.') { clear = false; break; }
                }
                if (!clear) continue;
                int steps = abs(to_pos - entrance) + (top + 1);
                long long add = (long long)steps * COST[c - 'A'];
                string ns = s;
                ns[room_offset + top] = '.';
                ns[h] = c;
                try_push(ns, cost + add);
            }
        }
    }
    return -1;
}

// Parse the input map and return the room contents per room (top to bottom).
vector<vector<char>> parse(const string& data) {
    vector<string> lines;
    stringstream ss(data);
    string line;
    while (getline(ss, line)) lines.push_back(line);
    vector<vector<char>> rooms(4);
    // Rooms are at columns 3, 5, 7, 9 in lines 2 and 3.
    for (int r = 0; r < 4; r++) {
        for (int row = 2; row < (int)lines.size() - 1; row++) {
            int col = 3 + r * 2;
            if (col < (int)lines[row].size() && (lines[row][col] >= 'A' && lines[row][col] <= 'D'))
                rooms[r].push_back(lines[row][col]);
        }
    }
    return rooms;
}

string make_state(const vector<vector<char>>& rooms, int D) {
    string s(7, '.');
    for (int r = 0; r < 4; r++)
        for (int d = 0; d < D; d++)
            s += rooms[r][d];
    return s;
}

// space: O(states)
// time:  O(states log states)
auto p1(const string& data) {
    auto rooms = parse(data);
    return solve(make_state(rooms, 2), 2);
}

// space: O(states)
// time:  O(states log states)
auto p2(const string& data) {
    auto rooms = parse(data);
    // Insert two rows between top and bottom of each room:
    // Room A: D, D
    // Room B: C, B
    // Room C: B, A
    // Room D: A, C
    vector<vector<char>> ext(4);
    const char insert[4][2] = {{'D','D'},{'C','B'},{'B','A'},{'A','C'}};
    for (int r = 0; r < 4; r++) {
        ext[r].push_back(rooms[r][0]);
        ext[r].push_back(insert[r][0]);
        ext[r].push_back(insert[r][1]);
        ext[r].push_back(rooms[r][1]);
    }
    return solve(make_state(ext, 4), 4);
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
