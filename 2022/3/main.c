// https://adventofcode.com/2022/day/3
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int prio(char c) {
    if (c >= 'a' && c <= 'z') return c - 'a' + 1;
    return c - 'A' + 27;
}

static long long mask_of(const char *s, size_t len) {
    long long m = 0;
    for (size_t i = 0; i < len; i++) m |= 1LL << prio(s[i]);
    return m;
}

// space: O(1)
// time:  O(n)
long long p1(const char *data, size_t n) {
    long long total = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : (size_t)(end - p);
        long long a = mask_of(p, len / 2);
        long long b = mask_of(p + len / 2, len - len / 2);
        long long c = a & b;
        total += __builtin_ctzll(c);
        p = nl ? nl + 1 : end;
    }
    return total;
}

// space: O(1)
// time:  O(n)
long long p2(const char *data, size_t n) {
    long long total = 0;
    const char *p = data, *end = data + n;
    int idx = 0;
    long long acc = ~0LL;
    while (p < end) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : (size_t)(end - p);
        long long m = mask_of(p, len);
        acc &= m;
        idx++;
        if (idx == 3) {
            total += __builtin_ctzll(acc);
            acc = ~0LL;
            idx = 0;
        }
        p = nl ? nl + 1 : end;
    }
    return total;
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
