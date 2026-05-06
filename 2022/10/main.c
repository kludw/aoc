// https://adventofcode.com/2022/day/10
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Calls cb(cycle_during, x_during) for each cycle 1..total.
typedef void (*tick_fn)(int cycle, int x, void *ctx);

static void run(const char *data, size_t n, tick_fn cb, void *ctx) {
    int x = 1;
    int cycle = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        const char *nl = strchr(p, '\n');
        if (p[0] == 'n') {
            cycle++;
            cb(cycle, x, ctx);
        } else {
            // addx N
            int v = atoi(p + 5);
            cycle++; cb(cycle, x, ctx);
            cycle++; cb(cycle, x, ctx);
            x += v;
        }
        p = nl ? nl + 1 : end;
    }
}

static void p1_cb(int cycle, int x, void *ctx) {
    long long *sum = (long long *)ctx;
    if ((cycle - 20) % 40 == 0 && cycle <= 220) *sum += (long long)cycle * x;
}

// space: O(1)
// time:  O(n)
long long p1(const char *data, size_t n) {
    long long sum = 0;
    run(data, n, p1_cb, &sum);
    return sum;
}

static void p2_cb(int cycle, int x, void *ctx) {
    char *screen = (char *)ctx;
    int pos = cycle - 1;
    int col = pos % 40;
    int row = pos / 40;
    if (row >= 6) return;
    if (abs(col - x) <= 1) screen[row * 41 + col] = '#';
}

// space: O(1)
// time:  O(n)
long long p2(const char *data, size_t n) {
    char screen[6 * 41 + 1];
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 40; j++) screen[i * 41 + j] = ' ';
        screen[i * 41 + 40] = '\n';
    }
    screen[6 * 41] = '\0';
    run(data, n, p2_cb, screen);
    printf("\n%s", screen);
    return 0;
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
    printf("2:");
    p2(data, sz);
    free(data);
    return 0;
}
