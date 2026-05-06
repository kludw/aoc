// https://adventofcode.com/2022/day/6
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long long find_marker(const char *data, size_t n, int k) {
    int counts[26] = {0};
    int distinct = 0;
    for (size_t i = 0; i < n; i++) {
        int c = data[i] - 'a';
        if (counts[c]++ == 0) distinct++;
        if ((int)i >= k) {
            int o = data[i - k] - 'a';
            if (--counts[o] == 0) distinct--;
        }
        if (distinct == k) return (long long)(i + 1);
    }
    return -1;
}

// space: O(1)
// time:  O(n)
long long p1(const char *data, size_t n) { return find_marker(data, n, 4); }

// space: O(1)
// time:  O(n)
long long p2(const char *data, size_t n) { return find_marker(data, n, 14); }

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
