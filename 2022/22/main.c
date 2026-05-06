// https://adventofcode.com/2022/day/22
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXR 220
#define MAXC 160

static char board[MAXR][MAXC];
static int row_w[MAXR];
static int H;

// Direction: 0=R, 1=D, 2=L, 3=U.
static const int dx[] = {0, 1, 0, -1};
static const int dy[] = {1, 0, -1, 0};

static int parse(const char *data, size_t n, char **path_out) {
    H = 0;
    for (int i = 0; i < MAXR; i++) row_w[i] = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        const char *nl = strchr(p, '\n');
        if (!nl) nl = end;
        size_t len = nl - p;
        if (len == 0) {
            // Path follows
            p = nl + 1;
            *path_out = strndup(p, end - p);
            return H;
        }
        for (size_t i = 0; i < len && i < MAXC; i++) board[H][i] = p[i];
        for (size_t i = len; i < MAXC; i++) board[H][i] = ' ';
        row_w[H] = len;
        H++;
        p = nl + 1;
    }
    return H;
}

// Wrap for part 1: in same row/col, find first non-space tile after wrap.
static void wrap1(int *r, int *c, int *d) {
    int nr = *r + dx[*d], nc = *c + dy[*d];
    if (nr < 0 || nr >= H || nc < 0 || nc >= MAXC || board[nr][nc] == ' ') {
        // Wrap
        if (*d == 0) {
            // Going right, wrap to leftmost non-space in row
            int j = 0;
            while (board[*r][j] == ' ') j++;
            nr = *r; nc = j;
        } else if (*d == 2) {
            // Going left, wrap to rightmost
            int j = MAXC - 1;
            while (j >= 0 && board[*r][j] == ' ') j--;
            nr = *r; nc = j;
        } else if (*d == 1) {
            // Going down, wrap to topmost in col
            int i = 0;
            while (i < H && (board[i][*c] == ' ' || board[i][*c] == 0)) i++;
            nr = i; nc = *c;
        } else {
            // Going up, wrap to bottommost
            int i = H - 1;
            while (i >= 0 && (board[i][*c] == ' ' || board[i][*c] == 0)) i--;
            nr = i; nc = *c;
        }
    }
    if (board[nr][nc] == '#') return; // blocked
    *r = nr; *c = nc;
}

// Cube wrap (specific to input layout).
// Layout:
//   .AB    A: rows 0-49,    cols 50-99
//   .C.    B: rows 0-49,    cols 100-149
//   DE.    C: rows 50-99,   cols 50-99
//   F..    D: rows 100-149, cols 0-49
//          E: rows 100-149, cols 50-99
//          F: rows 150-199, cols 0-49
static void wrap_cube(int *r, int *c, int *d) {
    int nr = *r + dx[*d], nc = *c + dy[*d], nd = *d;
    int wrap = 0;
    if (nr < 0 || nr >= H || nc < 0 || nc >= MAXC || board[nr][nc] == ' ' || board[nr][nc] == 0) wrap = 1;
    if (wrap) {
        int rr = *r, cc = *c;
        // Identify face.
        if (rr < 50 && cc >= 50 && cc < 100) { // A
            if (*d == 3) { nr = cc + 100; nc = 0; nd = 0; }
            else if (*d == 2) { nr = 149 - rr; nc = 0; nd = 0; }
        } else if (rr < 50 && cc >= 100) { // B
            if (*d == 3) { nr = 199; nc = cc - 100; nd = 3; }
            else if (*d == 0) { nr = 149 - rr; nc = 99; nd = 2; }
            else if (*d == 1) { nr = cc - 50; nc = 99; nd = 2; }
        } else if (rr >= 50 && rr < 100 && cc >= 50 && cc < 100) { // C
            if (*d == 0) { nr = 49; nc = rr + 50; nd = 3; }
            else if (*d == 2) { nr = 100; nc = rr - 50; nd = 1; }
        } else if (rr >= 100 && rr < 150 && cc < 50) { // D
            if (*d == 3) { nr = cc + 50; nc = 50; nd = 0; }
            else if (*d == 2) { nr = 149 - rr; nc = 50; nd = 0; }
        } else if (rr >= 100 && rr < 150 && cc >= 50 && cc < 100) { // E
            if (*d == 0) { nr = 149 - rr; nc = 149; nd = 2; }
            else if (*d == 1) { nr = cc + 100; nc = 49; nd = 2; }
        } else if (rr >= 150 && cc < 50) { // F
            if (*d == 0) { nr = 149; nc = rr - 100; nd = 3; }
            else if (*d == 1) { nr = 0; nc = cc + 100; nd = 1; }
            else if (*d == 2) { nr = 0; nc = rr - 100; nd = 1; }
        }
    }
    if (board[nr][nc] == '#') return;
    *r = nr; *c = nc; *d = nd;
}

static long long execute(const char *path, int part) {
    int r = 0;
    while (board[0][r] != '.') r++;
    int row = 0, col = r, d = 0;
    const char *p = path;
    while (*p) {
        if (*p >= '0' && *p <= '9') {
            int steps = 0;
            while (*p >= '0' && *p <= '9') steps = steps * 10 + (*p++ - '0');
            for (int i = 0; i < steps; i++) {
                if (part == 1) wrap1(&row, &col, &d);
                else wrap_cube(&row, &col, &d);
            }
        } else if (*p == 'L') { d = (d + 3) % 4; p++; }
        else if (*p == 'R') { d = (d + 1) % 4; p++; }
        else p++;
    }
    return 1000LL * (row + 1) + 4 * (col + 1) + d;
}

// space: O(R*C)
// time:  O(path)
long long p1(const char *data, size_t n) {
    char *path;
    parse(data, n, &path);
    long long r = execute(path, 1);
    free(path);
    return r;
}

// space: O(R*C)
// time:  O(path)
long long p2(const char *data, size_t n) {
    char *path;
    parse(data, n, &path);
    long long r = execute(path, 2);
    free(path);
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
