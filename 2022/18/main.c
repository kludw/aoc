// https://adventofcode.com/2022/day/18
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIM 24
// Grid extends from -1 to DIM (so DIM+2 wide). Index using +1 offset.

static unsigned char grid[DIM + 2][DIM + 2][DIM + 2];

static int dx[] = {-1, 1, 0, 0, 0, 0};
static int dy[] = {0, 0, -1, 1, 0, 0};
static int dz[] = {0, 0, 0, 0, -1, 1};

static int parse_cubes(const char *data, size_t n, int (*cubes)[3]) {
    int count = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        int x, y, z;
        if (sscanf(p, "%d,%d,%d", &x, &y, &z) == 3) {
            cubes[count][0] = x; cubes[count][1] = y; cubes[count][2] = z;
            count++;
        }
        const char *nl = strchr(p, '\n');
        p = nl ? nl + 1 : end;
    }
    return count;
}

// space: O(DIM^3)
// time:  O(N + DIM^3)
long long p1(const char *data, size_t n) {
    int (*cubes)[3] = malloc(sizeof(int[3]) * 4096);
    int nc = parse_cubes(data, n, cubes);
    memset(grid, 0, sizeof(grid));
    for (int i = 0; i < nc; i++) grid[cubes[i][0] + 1][cubes[i][1] + 1][cubes[i][2] + 1] = 1;
    long long total = 0;
    for (int i = 0; i < nc; i++) {
        int x = cubes[i][0] + 1, y = cubes[i][1] + 1, z = cubes[i][2] + 1;
        for (int d = 0; d < 6; d++) {
            int nx = x + dx[d], ny = y + dy[d], nz = z + dz[d];
            if (!grid[nx][ny][nz]) total++;
        }
    }
    free(cubes);
    return total;
}

// space: O(DIM^3)
// time:  O(N + DIM^3)
long long p2(const char *data, size_t n) {
    int (*cubes)[3] = malloc(sizeof(int[3]) * 4096);
    int nc = parse_cubes(data, n, cubes);
    memset(grid, 0, sizeof(grid));
    int mn[3] = {DIM, DIM, DIM}, mx[3] = {0, 0, 0};
    for (int i = 0; i < nc; i++) {
        for (int j = 0; j < 3; j++) {
            if (cubes[i][j] < mn[j]) mn[j] = cubes[i][j];
            if (cubes[i][j] > mx[j]) mx[j] = cubes[i][j];
        }
        grid[cubes[i][0] + 1][cubes[i][1] + 1][cubes[i][2] + 1] = 1;
    }
    // BFS from (mn[0]-1, mn[1]-1, mn[2]-1).
    int total = 0;
    int (*queue)[3] = malloc(sizeof(int[3]) * (DIM + 2) * (DIM + 2) * (DIM + 2));
    int qh = 0, qt = 0;
    int sx = mn[0], sy = mn[1], sz = mn[2];
    queue[qt][0] = sx; queue[qt][1] = sy; queue[qt][2] = sz; qt++;
    grid[sx + 1][sy + 1][sz + 1] = 2;
    while (qh < qt) {
        int x = queue[qh][0], y = queue[qh][1], z = queue[qh][2]; qh++;
        for (int d = 0; d < 6; d++) {
            int nx = x + dx[d], ny = y + dy[d], nz = z + dz[d];
            if (nx < mn[0] - 1 || nx > mx[0] + 1) continue;
            if (ny < mn[1] - 1 || ny > mx[1] + 1) continue;
            if (nz < mn[2] - 1 || nz > mx[2] + 1) continue;
            unsigned char *cell = &grid[nx + 1][ny + 1][nz + 1];
            if (*cell == 1) { total++; continue; }
            if (*cell == 2) continue;
            *cell = 2;
            queue[qt][0] = nx; queue[qt][1] = ny; queue[qt][2] = nz; qt++;
        }
    }
    free(queue); free(cubes);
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
