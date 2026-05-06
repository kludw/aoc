// https://adventofcode.com/2022/day/12
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_grid(const char *data, size_t n, char **g, int *W, int *H) {
    int w = 0;
    while (w < (int)n && data[w] != '\n') w++;
    int h = 0;
    char *grid = malloc(n);
    for (size_t i = 0; i < n; i++) {
        if (data[i] == '\n') h++;
        else grid[h * w + (i % (w + 1))] = data[i];
    }
    h++;
    *g = grid; *W = w; *H = h;
    return 0;
}

// BFS from end, target_predicate: 1 if S, 2 if 'a' or 'S'.
// In reverse BFS, edge from p to q exists if elevation(p) - 1 <= elevation(q).
static long long bfs(const char *data, size_t n, int target_any_a) {
    char *g; int W, H;
    parse_grid(data, n, &g, &W, &H);
    int sx=0, sy=0, ex=0, ey=0;
    for (int r = 0; r < H; r++) for (int c = 0; c < W; c++) {
        if (g[r * W + c] == 'S') { sx = r; sy = c; g[r * W + c] = 'a'; }
        if (g[r * W + c] == 'E') { ex = r; ey = c; g[r * W + c] = 'z'; }
    }
    int *dist = malloc(sizeof(int) * W * H);
    for (int i = 0; i < W * H; i++) dist[i] = -1;
    int *q = malloc(sizeof(int) * W * H);
    int qh = 0, qt = 0;
    dist[ex * W + ey] = 0;
    q[qt++] = ex * W + ey;
    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    long long result = -1;
    while (qh < qt) {
        int p = q[qh++];
        int r = p / W, c = p % W;
        char e = g[p];
        if (target_any_a && e == 'a') { result = dist[p]; break; }
        if (!target_any_a && r == sx && c == sy) { result = dist[p]; break; }
        for (int k = 0; k < 4; k++) {
            int nr = r + dx[k], nc = c + dy[k];
            if (nr < 0 || nr >= H || nc < 0 || nc >= W) continue;
            int np = nr * W + nc;
            if (dist[np] != -1) continue;
            // Reverse: forward edge is current -> next where g[next] - g[current] <= 1.
            // Reverse: we're walking from end backwards, so consider neighbor where g[p] - g[np] <= 1.
            if (e - g[np] > 1) continue;
            dist[np] = dist[p] + 1;
            q[qt++] = np;
        }
    }
    free(g); free(dist); free(q);
    return result;
}

long long p1(const char *data, size_t n) { return bfs(data, n, 0); }
long long p2(const char *data, size_t n) { return bfs(data, n, 1); }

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
