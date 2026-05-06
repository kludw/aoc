// https://adventofcode.com/2022/day/7
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Computes all directory sizes by walking the shell trace.
// Returns count; sizes go into out[].
static int collect_sizes(const char *data, size_t n, long long *out) {
    long long stack[64];
    int sp = 0;
    int count = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : (size_t)(end - p);
        if (len > 4 && p[0] == '$' && p[2] == 'c' && p[3] == 'd') {
            // $ cd <name>
            const char *name = p + 5;
            if (name[0] == '/') {
                // pop everything (record sizes)
                while (sp > 0) {
                    long long v = stack[--sp];
                    out[count++] = v;
                    if (sp > 0) stack[sp - 1] += v;
                }
                stack[sp++] = 0;
            } else if (name[0] == '.' && name[1] == '.') {
                long long v = stack[--sp];
                out[count++] = v;
                if (sp > 0) stack[sp - 1] += v;
            } else {
                stack[sp++] = 0;
            }
        } else if (p[0] >= '0' && p[0] <= '9') {
            long long size = 0;
            const char *q = p;
            while (*q >= '0' && *q <= '9') size = size * 10 + (*q++ - '0');
            stack[sp - 1] += size;
        }
        // Skip $ ls and dir lines.
        p = nl ? nl + 1 : end;
    }
    while (sp > 0) {
        long long v = stack[--sp];
        out[count++] = v;
        if (sp > 0) stack[sp - 1] += v;
    }
    return count;
}

// space: O(dirs)
// time:  O(n)
long long p1(const char *data, size_t n) {
    long long *sizes = malloc(sizeof(long long) * 1024);
    int c = collect_sizes(data, n, sizes);
    long long total = 0;
    for (int i = 0; i < c; i++) if (sizes[i] <= 100000) total += sizes[i];
    free(sizes);
    return total;
}

// space: O(dirs)
// time:  O(n)
long long p2(const char *data, size_t n) {
    long long *sizes = malloc(sizeof(long long) * 1024);
    int c = collect_sizes(data, n, sizes);
    long long root = 0;
    for (int i = 0; i < c; i++) if (sizes[i] > root) root = sizes[i];
    long long need = root - 40000000LL;
    long long best = root;
    for (int i = 0; i < c; i++) if (sizes[i] >= need && sizes[i] < best) best = sizes[i];
    free(sizes);
    return best;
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
