// https://adventofcode.com/2022/day/15
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { long long sx, sy, bx, by, r; } Sensor;

static int parse(const char *data, size_t n, Sensor *s) {
    int count = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        long long sx, sy, bx, by;
        if (sscanf(p, "Sensor at x=%lld, y=%lld: closest beacon is at x=%lld, y=%lld",
                   &sx, &sy, &bx, &by) == 4) {
            s[count].sx = sx; s[count].sy = sy;
            s[count].bx = bx; s[count].by = by;
            s[count].r = llabs(sx - bx) + llabs(sy - by);
            count++;
        }
        const char *nl = strchr(p, '\n');
        p = nl ? nl + 1 : end;
    }
    return count;
}

typedef struct { long long lo, hi; } Range;

static int cmp_range(const void *a, const void *b) {
    long long la = ((const Range *)a)->lo, lb = ((const Range *)b)->lo;
    return (la > lb) - (la < lb);
}

// Returns number of merged intervals; fills out[]; intervals are inclusive [lo,hi].
static int row_intervals(Sensor *s, int n, long long y, Range *out) {
    Range tmp[256];
    int k = 0;
    for (int i = 0; i < n; i++) {
        long long dy = llabs(s[i].sy - y);
        if (dy > s[i].r) continue;
        long long w = s[i].r - dy;
        tmp[k].lo = s[i].sx - w;
        tmp[k].hi = s[i].sx + w;
        k++;
    }
    if (k == 0) return 0;
    qsort(tmp, k, sizeof(Range), cmp_range);
    int m = 0;
    out[m++] = tmp[0];
    for (int i = 1; i < k; i++) {
        if (tmp[i].lo <= out[m - 1].hi + 1) {
            if (tmp[i].hi > out[m - 1].hi) out[m - 1].hi = tmp[i].hi;
        } else {
            out[m++] = tmp[i];
        }
    }
    return m;
}

// space: O(n)
// time:  O(n log n)
long long p1(const char *data, size_t n) {
    Sensor s[64];
    int ns = parse(data, n, s);
    Range r[64];
    long long Y = 2000000;
    int m = row_intervals(s, ns, Y, r);
    long long covered = 0;
    for (int i = 0; i < m; i++) covered += r[i].hi - r[i].lo + 1;
    // Subtract beacons on the row (counted in covered).
    long long bx_seen[64]; int nbs = 0;
    for (int i = 0; i < ns; i++) {
        if (s[i].by == Y) {
            int dup = 0;
            for (int j = 0; j < nbs; j++) if (bx_seen[j] == s[i].bx) { dup = 1; break; }
            if (!dup) {
                bx_seen[nbs++] = s[i].bx;
                covered--;
            }
        }
    }
    return covered;
}

// space: O(n)
// time:  O(n^2 * MAX)
long long p2(const char *data, size_t n) {
    Sensor s[64];
    int ns = parse(data, n, s);
    Range r[64];
    long long MAX = 4000000;
    for (long long y = 0; y <= MAX; y++) {
        int m = row_intervals(s, ns, y, r);
        long long x = 0;
        for (int i = 0; i < m; i++) {
            if (r[i].lo > x) {
                return x * 4000000LL + y;
            }
            if (r[i].hi >= x) x = r[i].hi + 1;
            if (x > MAX) break;
        }
        if (x <= MAX) return x * 4000000LL + y;
    }
    return -1;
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
