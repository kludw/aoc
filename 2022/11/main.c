// https://adventofcode.com/2022/day/11
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MONKEYS 16
#define MAX_ITEMS 64

typedef struct {
    long long items[MAX_ITEMS];
    int n_items;
    char op_type; // '+' or '*'
    long long op_val; // -1 = "old"
    long long divisor;
    int true_target, false_target;
    long long inspections;
} Monkey;

static int parse(const char *data, Monkey *monkeys) {
    int n = 0;
    const char *p = data;
    while (p && *p) {
        if (strncmp(p, "Monkey", 6) != 0) { p++; continue; }
        Monkey *m = &monkeys[n++];
        m->n_items = 0;
        m->inspections = 0;
        // Skip to "Starting items: "
        p = strstr(p, "Starting items: ") + 16;
        while (*p && *p != '\n') {
            long long v = 0;
            while (*p >= '0' && *p <= '9') v = v * 10 + (*p++ - '0');
            m->items[m->n_items++] = v;
            if (*p == ',') p += 2;
        }
        // Skip to "new = old "
        p = strstr(p, "new = old ") + 10;
        m->op_type = *p++;
        p++; // space
        if (strncmp(p, "old", 3) == 0) {
            m->op_val = -1;
            p += 3;
        } else {
            long long v = 0;
            while (*p >= '0' && *p <= '9') v = v * 10 + (*p++ - '0');
            m->op_val = v;
        }
        p = strstr(p, "divisible by ") + 13;
        long long d = 0;
        while (*p >= '0' && *p <= '9') d = d * 10 + (*p++ - '0');
        m->divisor = d;
        p = strstr(p, "throw to monkey ") + 16;
        m->true_target = atoi(p);
        p = strstr(p, "throw to monkey ") + 16;
        m->false_target = atoi(p);
    }
    return n;
}

static long long simulate(Monkey *monkeys, int n, int rounds, int part) {
    long long mod = 1;
    for (int i = 0; i < n; i++) mod *= monkeys[i].divisor;
    for (int r = 0; r < rounds; r++) {
        for (int i = 0; i < n; i++) {
            Monkey *m = &monkeys[i];
            for (int k = 0; k < m->n_items; k++) {
                long long w = m->items[k];
                long long v = m->op_val == -1 ? w : m->op_val;
                if (m->op_type == '+') w += v; else w *= v;
                if (part == 1) w /= 3;
                else w %= mod;
                int t = (w % m->divisor == 0) ? m->true_target : m->false_target;
                monkeys[t].items[monkeys[t].n_items++] = w;
                m->inspections++;
            }
            m->n_items = 0;
        }
    }
    long long a = 0, b = 0;
    for (int i = 0; i < n; i++) {
        long long c = monkeys[i].inspections;
        if (c > a) { b = a; a = c; }
        else if (c > b) b = c;
    }
    return a * b;
}

// space: O(monkeys*items)
// time:  O(rounds*monkeys*items)
long long p1(const char *data, size_t n) {
    Monkey monkeys[MAX_MONKEYS];
    int m = parse(data, monkeys);
    return simulate(monkeys, m, 20, 1);
}

// space: O(monkeys*items)
// time:  O(rounds*monkeys*items)
long long p2(const char *data, size_t n) {
    Monkey monkeys[MAX_MONKEYS];
    int m = parse(data, monkeys);
    return simulate(monkeys, m, 10000, 2);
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
