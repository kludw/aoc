// https://adventofcode.com/2022/day/25
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long long snafu_to_dec(const char *s, size_t len) {
    long long v = 0;
    for (size_t i = 0; i < len; i++) {
        int d;
        switch (s[i]) {
            case '2': d = 2; break;
            case '1': d = 1; break;
            case '0': d = 0; break;
            case '-': d = -1; break;
            case '=': d = -2; break;
            default: continue;
        }
        v = v * 5 + d;
    }
    return v;
}

static void dec_to_snafu(long long n, char *out) {
    char buf[64];
    int k = 0;
    while (n > 0) {
        int r = n % 5;
        n /= 5;
        if (r > 2) { r -= 5; n++; }
        char c;
        if (r == -2) c = '=';
        else if (r == -1) c = '-';
        else c = '0' + r;
        buf[k++] = c;
    }
    if (k == 0) buf[k++] = '0';
    for (int i = 0; i < k; i++) out[i] = buf[k - 1 - i];
    out[k] = '\0';
}

// Day 25 has no part 2.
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
    long long total = 0;
    const char *p = data, *end = data + sz;
    while (p < end) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : (size_t)(end - p);
        total += snafu_to_dec(p, len);
        p = nl ? nl + 1 : end;
    }
    char out[64];
    dec_to_snafu(total, out);
    printf("1: %s\n", out);
    free(data);
    return 0;
}
