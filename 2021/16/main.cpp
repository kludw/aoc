// https://adventofcode.com/2021/day/16
#include <bits/stdc++.h>
using namespace std;

string hex_to_bits(const string& hex) {
    string b;
    for (char c : hex) {
        int v = (c >= 'A') ? (c - 'A' + 10) : (c - '0');
        for (int i = 3; i >= 0; i--) b += ((v >> i) & 1) ? '1' : '0';
    }
    return b;
}

long long read_bits(const string& bits, size_t& pos, int n) {
    long long v = 0;
    for (int i = 0; i < n; i++) v = v * 2 + (bits[pos++] - '0');
    return v;
}

// Parses a packet, advancing pos. Returns {version_sum, value}.
pair<long long, long long> parse_packet(const string& bits, size_t& pos) {
    int version = read_bits(bits, pos, 3);
    int type = read_bits(bits, pos, 3);
    long long vsum = version;
    if (type == 4) {
        long long val = 0;
        while (true) {
            int prefix = read_bits(bits, pos, 1);
            val = val * 16 + read_bits(bits, pos, 4);
            if (prefix == 0) break;
        }
        return {vsum, val};
    }
    vector<long long> sub_vals;
    int len_type = read_bits(bits, pos, 1);
    if (len_type == 0) {
        int total_len = read_bits(bits, pos, 15);
        size_t end = pos + total_len;
        while (pos < end) {
            auto [vs, v] = parse_packet(bits, pos);
            vsum += vs;
            sub_vals.push_back(v);
        }
    } else {
        int n = read_bits(bits, pos, 11);
        for (int i = 0; i < n; i++) {
            auto [vs, v] = parse_packet(bits, pos);
            vsum += vs;
            sub_vals.push_back(v);
        }
    }
    long long val = 0;
    switch (type) {
        case 0: for (auto v : sub_vals) val += v; break;
        case 1: val = 1; for (auto v : sub_vals) val *= v; break;
        case 2: val = *min_element(sub_vals.begin(), sub_vals.end()); break;
        case 3: val = *max_element(sub_vals.begin(), sub_vals.end()); break;
        case 5: val = sub_vals[0] > sub_vals[1] ? 1 : 0; break;
        case 6: val = sub_vals[0] < sub_vals[1] ? 1 : 0; break;
        case 7: val = sub_vals[0] == sub_vals[1] ? 1 : 0; break;
    }
    return {vsum, val};
}

// space: O(n)
// time:  O(n)
auto p1(const string& data) {
    string bits = hex_to_bits(data);
    size_t pos = 0;
    auto [vs, _] = parse_packet(bits, pos);
    return vs;
}

// space: O(n)
// time:  O(n)
auto p2(const string& data) {
    string bits = hex_to_bits(data);
    size_t pos = 0;
    auto [_, v] = parse_packet(bits, pos);
    return v;
}

int main() {
    ifstream f("input.txt");
    string data((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    while (!data.empty() && (data.back() == '\n' || data.back() == '\r')) data.pop_back();
    cout << "1: " << p1(data) << "\n";
    cout << "2: " << p2(data) << "\n";
}
