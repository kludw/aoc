// https://adventofcode.com/2022/day/23
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define G 400
#define OFF 165 // input is ~70 wide, allow 1000 rounds expansion

static char grid[G][G];

static int parse(const char *data, size_t n) {
    int r = 0, c = 0;
    int count = 0;
    for (int i = 0; i < G; i++) for (int j = 0; j < G; j++) grid[i][j] = 0;
    for (size_t i = 0; i < n; i++) {
        if (data[i] == '\n') { r++; c = 0; continue; }
        if (data[i] == '#') {
            grid[r + OFF][c + OFF] = 1;
            count++;
        }
        c++;
    }
    return count;
}

// Returns 1 if any elf moved.
static int round_step(int round_num) {
    // 4 main directions: N, S, W, E.
    // Order rotates each round.
    static const int main_dr[] = {-1, 1, 0, 0};
    static const int main_dc[] = {0, 0, -1, 1};
    // For each direction d, which 3 neighbor offsets to check:
    static const int check_dr[4][3] = { {-1,-1,-1}, {1,1,1}, {-1,0,1}, {-1,0,1} };
    static const int check_dc[4][3] = { {-1,0,1}, {-1,0,1}, {-1,-1,-1}, {1,1,1} };

    // Proposals: for each cell, count how many elves propose to move there.
    // We use a parallel grid of (proposer_r, proposer_c) plus a count.
    static short prop_count[G][G];
    static short prop_pr[G][G], prop_pc[G][G];
    for (int i = 0; i < G; i++) for (int j = 0; j < G; j++) prop_count[i][j] = 0;

    int moved = 0;
    for (int r = 0; r < G; r++) for (int c = 0; c < G; c++) {
        if (!grid[r][c]) continue;
        // Check if any neighbor has an elf.
        int any_neighbor = 0;
        for (int dr = -1; dr <= 1; dr++) for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            if (grid[r + dr][c + dc]) { any_neighbor = 1; goto done_check; }
        }
        done_check:
        if (!any_neighbor) continue;
        // Try each of 4 directions starting at (round_num % 4).
        for (int k = 0; k < 4; k++) {
            int d = (round_num + k) % 4;
            int blocked = 0;
            for (int j = 0; j < 3; j++) {
                if (grid[r + check_dr[d][j]][c + check_dc[d][j]]) { blocked = 1; break; }
            }
            if (!blocked) {
                int nr = r + main_dr[d], nc = c + main_dc[d];
                prop_count[nr][nc]++;
                prop_pr[nr][nc] = r;
                prop_pc[nr][nc] = c;
                break;
            }
        }
    }
    // Apply proposals.
    for (int r = 0; r < G; r++) for (int c = 0; c < G; c++) {
        if (prop_count[r][c] == 1) {
            grid[prop_pr[r][c]][prop_pc[r][c]] = 0;
            grid[r][c] = 1;
            moved = 1;
        }
    }
    return moved;
}

// space: O(G^2)
// time:  O(rounds * G^2)
long long p1(const char *data, size_t n) {
    parse(data, n);
    for (int r = 0; r < 10; r++) round_step(r);
    int rmin = G, rmax = 0, cmin = G, cmax = 0, count = 0;
    for (int r = 0; r < G; r++) for (int c = 0; c < G; c++) {
        if (grid[r][c]) {
            if (r < rmin) rmin = r;
            if (r > rmax) rmax = r;
            if (c < cmin) cmin = c;
            if (c > cmax) cmax = c;
            count++;
        }
    }
    return (long long)(rmax - rmin + 1) * (cmax - cmin + 1) - count;
}

// space: O(G^2)
// time:  O(rounds * G^2)
long long p2(const char *data, size_t n) {
    parse(data, n);
    for (int r = 0; ; r++) {
        if (!round_step(r)) return r + 1;
    }
}

int main(void) {
    FILE *f = fopen("input.txt", "rb");
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *data = malloc(sz + 1);
    fread(data, 1, sz, f);
    data[sz] = '\0';
    fclose(f);
    while (sz > 0 && (data[sz - 1] == '\n' || data[sz - 1] == '\r')) data[--sz] = '\0';
    printf("1: %lld\n", p1(data, sz));
    printf("2: %lld\n", p2(data, sz));
    free(data);
    return 0;
}
