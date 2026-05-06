// https://adventofcode.com/2022/day/24
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXR 30
#define MAXC 130

static int H, W; // inner dimensions
static char init[MAXR][MAXC];

static void parse(const char *data, size_t n) {
    int rows = 0, cols = 0;
    int r = 0, c = 0;
    for (size_t i = 0; i < n; i++) {
        if (data[i] == '\n') {
            if (cols == 0) cols = c;
            c = 0;
            r++;
        } else {
            init[r][c++] = data[i];
        }
    }
    if (c > 0) r++;
    rows = r;
    H = rows - 2;
    W = cols - 2;
}

// Returns 1 if (r, c) is blocked by a blizzard at time t. r, c are 0-indexed in inner coords.
static int blocked(int r, int c, int t) {
    int rt = ((r - t) % H + H) % H;
    int rdt = ((r + t) % H + H) % H;
    int ct = ((c - t) % W + W) % W;
    int cdt = ((c + t) % W + W) % W;
    if (init[1 + r][1 + ct] == '>') return 1;
    if (init[1 + r][1 + cdt] == '<') return 1;
    if (init[1 + rt][1 + c] == 'v') return 1;
    if (init[1 + rdt][1 + c] == '^') return 1;
    return 0;
}

static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

// BFS from (sr, sc) to (er, ec) starting at time t0, returns time arrived.
// sr, sc, er, ec are inner coords; -1 sentinel means in start/end gap (outside grid).
static long long bfs(int sr, int sc, int er, int ec, int t0) {
    int period = (H * W) / gcd(H, W);
    // visited[t_mod_period][r][c]
    char *visited = calloc(period * H * W, 1);
    // Special handling: start and end are outside the grid.
    int *queue_r = malloc(sizeof(int) * 4 * period * H * W);
    int *queue_c = malloc(sizeof(int) * 4 * period * H * W);
    int *queue_t = malloc(sizeof(int) * 4 * period * H * W);
    int qh = 0, qt = 0;
    queue_r[qt] = sr; queue_c[qt] = sc; queue_t[qt] = t0; qt++;
    int dx[] = {0, 1, 0, -1, 0};
    int dy[] = {0, 0, 1, 0, -1};
    long long result = -1;
    while (qh < qt) {
        int r = queue_r[qh], c = queue_c[qh], t = queue_t[qh]; qh++;
        if (r == er && c == ec) { result = t; break; }
        int nt = t + 1;
        for (int d = 0; d < 5; d++) {
            int nr = r + dx[d], nc = c + dy[d];
            if (nr == er && nc == ec) {
                queue_r[qt] = nr; queue_c[qt] = nc; queue_t[qt] = nt; qt++;
                continue;
            }
            if (nr == sr && nc == sc) {
                // Wait at start (only valid if no blizzards there, which is always for outside-grid)
                if (!visited[(nt % period) * H * W + 0]) {
                    // We'll mark the start as r=-1, c=-1 with no visited tracking; just always allow.
                }
                // simpler: just push without dedup if it's the start sentinel.
                queue_r[qt] = nr; queue_c[qt] = nc; queue_t[qt] = nt; qt++;
                continue;
            }
            if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
            if (blocked(nr, nc, nt)) continue;
            int idx = (nt % period) * H * W + nr * W + nc;
            if (visited[idx]) continue;
            visited[idx] = 1;
            queue_r[qt] = nr; queue_c[qt] = nc; queue_t[qt] = nt; qt++;
        }
    }
    free(visited); free(queue_r); free(queue_c); free(queue_t);
    return result;
}

// space: O(period * H * W)
// time:  O(period * H * W)
long long p1(const char *data, size_t n) {
    parse(data, n);
    // Find start and end columns in top/bottom rows.
    int sc = -1, ec = -1;
    for (int c = 0; c < W; c++) if (init[0][1 + c] == '.') sc = c;
    for (int c = 0; c < W; c++) if (init[H + 1][1 + c] == '.') ec = c;
    return bfs(-1, sc, H, ec, 0);
}

// space: O(period * H * W)
// time:  O(3 * period * H * W)
long long p2(const char *data, size_t n) {
    parse(data, n);
    int sc = -1, ec = -1;
    for (int c = 0; c < W; c++) if (init[0][1 + c] == '.') sc = c;
    for (int c = 0; c < W; c++) if (init[H + 1][1 + c] == '.') ec = c;
    long long t1 = bfs(-1, sc, H, ec, 0);
    long long t2 = bfs(H, ec, -1, sc, t1);
    long long t3 = bfs(-1, sc, H, ec, t2);
    return t3;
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
