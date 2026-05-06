// https://adventofcode.com/2022/day/20
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long long mix(const long long *values, int n, long long key, int rounds) {
    long long *val = malloc(sizeof(long long) * n);
    int *prev = malloc(sizeof(int) * n);
    int *next = malloc(sizeof(int) * n);
    int zero_idx = -1;
    for (int i = 0; i < n; i++) {
        val[i] = values[i] * key;
        prev[i] = (i - 1 + n) % n;
        next[i] = (i + 1) % n;
        if (val[i] == 0) zero_idx = i;
    }
    long long mod = n - 1;
    for (int r = 0; r < rounds; r++) {
        for (int i = 0; i < n; i++) {
            long long v = val[i];
            long long shift = ((v % mod) + mod) % mod;
            if (shift == 0) continue;
            // Remove i from list.
            int p = prev[i], q = next[i];
            next[p] = q; prev[q] = p;
            // Walk shift steps from p (which is now in the list).
            int cur = p;
            for (long long s = 0; s < shift; s++) cur = next[cur];
            // Insert i after cur.
            int nx = next[cur];
            next[cur] = i; prev[i] = cur;
            next[i] = nx; prev[nx] = i;
        }
    }
    long long ans = 0;
    int cur = zero_idx;
    for (int k = 0; k < 3; k++) {
        for (int j = 0; j < 1000; j++) cur = next[cur];
        ans += val[cur];
    }
    free(val); free(prev); free(next);
    return ans;
}

static int parse(const char *data, size_t n, long long *out) {
    int count = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        long long v = 0;
        int neg = 0;
        if (*p == '-') { neg = 1; p++; }
        while (*p >= '0' && *p <= '9') v = v * 10 + (*p++ - '0');
        out[count++] = neg ? -v : v;
        while (p < end && (*p == '\n' || *p == '\r')) p++;
    }
    return count;
}

// space: O(n)
// time:  O(n^2)
long long p1(const char *data, size_t n) {
    long long *vals = malloc(sizeof(long long) * 10000);
    int nv = parse(data, n, vals);
    long long r = mix(vals, nv, 1, 1);
    free(vals);
    return r;
}

// space: O(n)
// time:  O(n^2 * rounds)
long long p2(const char *data, size_t n) {
    long long *vals = malloc(sizeof(long long) * 10000);
    int nv = parse(data, n, vals);
    long long r = mix(vals, nv, 811589153LL, 10);
    free(vals);
    return r;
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
