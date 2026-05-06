// https://adventofcode.com/2022/day/14
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define W 1000
#define H 200

static char grid[H][W];

static void parse(const char *data, size_t n, int *max_y) {
    *max_y = 0;
    for (int i = 0; i < H; i++) for (int j = 0; j < W; j++) grid[i][j] = '.';
    const char *p = data, *end = data + n;
    while (p < end) {
        const char *nl = strchr(p, '\n');
        if (!nl) nl = end;
        int px = -1, py = -1;
        const char *q = p;
        while (q < nl) {
            int x = 0, y = 0;
            while (*q >= '0' && *q <= '9') x = x * 10 + (*q++ - '0');
            q++; // ,
            while (*q >= '0' && *q <= '9') y = y * 10 + (*q++ - '0');
            if (px >= 0) {
                int x1 = px < x ? px : x, x2 = px > x ? px : x;
                int y1 = py < y ? py : y, y2 = py > y ? py : y;
                for (int xi = x1; xi <= x2; xi++)
                    for (int yi = y1; yi <= y2; yi++) grid[yi][xi] = '#';
            }
            px = x; py = y;
            if (y > *max_y) *max_y = y;
            // skip " -> "
            while (q < nl && (*q == ' ' || *q == '-' || *q == '>')) q++;
        }
        p = nl + 1;
    }
}

// Drops one grain from (500, 0). Returns 1 if it rested, 0 if fell into abyss (or to max_y).
// For part 2: floor at max_y + 2; sand rests if it would settle on the floor.
static int drop(int max_y, int with_floor) {
    int x = 500, y = 0;
    if (grid[0][500] == 'o') return 0; // blocked at source
    while (1) {
        int floor = max_y + 2;
        if (with_floor && y + 1 == floor) {
            grid[y][x] = 'o';
            return 1;
        }
        if (!with_floor && y > max_y) return 0;
        if (grid[y + 1][x] == '.') { y++; continue; }
        if (grid[y + 1][x - 1] == '.') { y++; x--; continue; }
        if (grid[y + 1][x + 1] == '.') { y++; x++; continue; }
        grid[y][x] = 'o';
        return 1;
    }
}

// space: O(W*H)
// time:  O(units * H)
long long p1(const char *data, size_t n) {
    int max_y;
    parse(data, n, &max_y);
    long long count = 0;
    while (drop(max_y, 0)) count++;
    return count;
}

// space: O(W*H)
// time:  O(units * H)
long long p2(const char *data, size_t n) {
    int max_y;
    parse(data, n, &max_y);
    long long count = 0;
    while (drop(max_y, 1)) {
        count++;
        if (grid[0][500] == 'o') break;
    }
    return count;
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
