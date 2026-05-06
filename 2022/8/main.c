// https://adventofcode.com/2022/day/8
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_grid(const char *data, size_t n, int **g) {
    int W = 0;
    while (W < (int)n && data[W] != '\n') W++;
    int H = 0;
    int *grid = malloc(sizeof(int) * (n / (W + 1) + 1) * W);
    for (size_t i = 0; i < n; i++) {
        if (data[i] == '\n') H++;
        else if (data[i] >= '0' && data[i] <= '9') {
            grid[H * W + (i % (W + 1))] = data[i] - '0';
        }
    }
    H++; // final line
    *g = grid;
    return W | (H << 16);
}

// space: O(W*H)
// time:  O(W*H)
long long p1(const char *data, size_t n) {
    int *g; int wh = parse_grid(data, n, &g);
    int W = wh & 0xFFFF, H = wh >> 16;
    char *vis = calloc(W * H, 1);
    for (int r = 0; r < H; r++) {
        int mx = -1;
        for (int c = 0; c < W; c++) { if (g[r * W + c] > mx) { vis[r * W + c] = 1; mx = g[r * W + c]; } }
        mx = -1;
        for (int c = W - 1; c >= 0; c--) { if (g[r * W + c] > mx) { vis[r * W + c] = 1; mx = g[r * W + c]; } }
    }
    for (int c = 0; c < W; c++) {
        int mx = -1;
        for (int r = 0; r < H; r++) { if (g[r * W + c] > mx) { vis[r * W + c] = 1; mx = g[r * W + c]; } }
        mx = -1;
        for (int r = H - 1; r >= 0; r--) { if (g[r * W + c] > mx) { vis[r * W + c] = 1; mx = g[r * W + c]; } }
    }
    long long total = 0;
    for (int i = 0; i < W * H; i++) total += vis[i];
    free(g); free(vis);
    return total;
}

// space: O(W*H)
// time:  O(W*H*max(W,H))
long long p2(const char *data, size_t n) {
    int *g; int wh = parse_grid(data, n, &g);
    int W = wh & 0xFFFF, H = wh >> 16;
    long long best = 0;
    for (int r = 0; r < H; r++) for (int c = 0; c < W; c++) {
        int h = g[r * W + c];
        long long score = 1;
        int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int cnt = 0, nr = r, nc = c;
            while (1) {
                nr += dx[d]; nc += dy[d];
                if (nr < 0 || nr >= H || nc < 0 || nc >= W) break;
                cnt++;
                if (g[nr * W + nc] >= h) break;
            }
            score *= cnt;
        }
        if (score > best) best = score;
    }
    free(g);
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
