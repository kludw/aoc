// https://adventofcode.com/2022/day/9
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID 1024
#define OFFSET 512

static int sgn(int x) { return (x > 0) - (x < 0); }

// space: O(GRID^2)
// time:  O(steps*K)
static long long simulate(const char *data, size_t n, int K) {
    int x[16], y[16];
    for (int i = 0; i < K; i++) { x[i] = 0; y[i] = 0; }
    char *seen = calloc(GRID * GRID, 1);
    seen[OFFSET * GRID + OFFSET] = 1;
    long long count = 1;
    const char *p = data, *end = data + n;
    while (p < end) {
        char dir = p[0];
        int steps = 0;
        const char *q = p + 2;
        while (*q >= '0' && *q <= '9') steps = steps * 10 + (*q++ - '0');
        int dx = 0, dy = 0;
        switch (dir) {
            case 'U': dy = 1; break;
            case 'D': dy = -1; break;
            case 'L': dx = -1; break;
            case 'R': dx = 1; break;
        }
        for (int s = 0; s < steps; s++) {
            x[0] += dx; y[0] += dy;
            for (int i = 1; i < K; i++) {
                int ddx = x[i - 1] - x[i], ddy = y[i - 1] - y[i];
                if (abs(ddx) > 1 || abs(ddy) > 1) {
                    x[i] += sgn(ddx);
                    y[i] += sgn(ddy);
                }
            }
            int tx = x[K - 1] + OFFSET, ty = y[K - 1] + OFFSET;
            if (!seen[ty * GRID + tx]) { seen[ty * GRID + tx] = 1; count++; }
        }
        const char *nl = strchr(p, '\n');
        p = nl ? nl + 1 : end;
    }
    free(seen);
    return count;
}

long long p1(const char *data, size_t n) { return simulate(data, n, 2); }
long long p2(const char *data, size_t n) { return simulate(data, n, 10); }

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
