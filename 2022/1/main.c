// https://adventofcode.com/2022/day/1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Computes per-elf totals into out array, returns count.
static int totals(const char *data, long long *out) {
    int count = 0;
    long long cur = 0;
    int in_num = 0;
    long long n = 0;
    const char *p = data;
    while (*p) {
        if (*p == '\n') {
            if (in_num) { cur += n; n = 0; in_num = 0; }
            else { out[count++] = cur; cur = 0; }
        } else {
            n = n * 10 + (*p - '0');
            in_num = 1;
        }
        p++;
    }
    if (in_num) cur += n;
    out[count++] = cur;
    return count;
}

// space: O(n)
// time:  O(n)
long long p1(const char *data, size_t n) {
    (void)n;
    long long *t = malloc(sizeof(long long) * 10000);
    int c = totals(data, t);
    long long best = 0;
    for (int i = 0; i < c; i++) if (t[i] > best) best = t[i];
    free(t);
    return best;
}

static int cmp_desc(const void *a, const void *b) {
    long long x = *(const long long *)a, y = *(const long long *)b;
    return (y > x) - (y < x);
}

// space: O(n)
// time:  O(n log n)
long long p2(const char *data, size_t n) {
    (void)n;
    long long *t = malloc(sizeof(long long) * 10000);
    int c = totals(data, t);
    qsort(t, c, sizeof(long long), cmp_desc);
    long long s = t[0] + t[1] + t[2];
    free(t);
    return s;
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
