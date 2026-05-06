// https://adventofcode.com/2022/day/4
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_line(const char *p, int *a, int *b, int *c, int *d) {
    return sscanf(p, "%d-%d,%d-%d", a, b, c, d) == 4;
}

// space: O(1)
// time:  O(n)
long long p1(const char *data, size_t n) {
    long long total = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        int a, b, c, d;
        if (parse_line(p, &a, &b, &c, &d)) {
            if ((a <= c && b >= d) || (c <= a && d >= b)) total++;
        }
        const char *nl = strchr(p, '\n');
        p = nl ? nl + 1 : end;
    }
    return total;
}

// space: O(1)
// time:  O(n)
long long p2(const char *data, size_t n) {
    long long total = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        int a, b, c, d;
        if (parse_line(p, &a, &b, &c, &d)) {
            if (!(b < c || d < a)) total++;
        }
        const char *nl = strchr(p, '\n');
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
