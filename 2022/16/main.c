// https://adventofcode.com/2022/day/16
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXV 64
#define INF 1000000

static char names[MAXV][3];
static int nv = 0;
static int flow[MAXV];
static int adj[MAXV][MAXV]; // adj matrix of distances
static int n_edges[MAXV];
static int edges[MAXV][16];

static int find_or_add(const char *s) {
    for (int i = 0; i < nv; i++)
        if (names[i][0] == s[0] && names[i][1] == s[1]) return i;
    names[nv][0] = s[0]; names[nv][1] = s[1]; names[nv][2] = 0;
    flow[nv] = 0;
    n_edges[nv] = 0;
    return nv++;
}

static void parse(const char *data, size_t n) {
    nv = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        const char *nl = strchr(p, '\n');
        if (!nl) nl = end;
        // "Valve XX has flow rate=NN; tunnels lead to valves XX, YY"
        int idx = find_or_add(p + 6);
        const char *eq = strchr(p, '=');
        flow[idx] = atoi(eq + 1);
        const char *valves = strstr(p, "valve");
        // Skip "valves " or "valve "
        valves = strchr(valves, ' ') + 1;
        n_edges[idx] = 0;
        while (valves < nl) {
            int n_idx = find_or_add(valves);
            edges[idx][n_edges[idx]++] = n_idx;
            valves += 2;
            if (*valves == ',') valves += 2;
            else break;
        }
        p = nl + 1;
    }
    // Build adjacency matrix.
    for (int i = 0; i < nv; i++) for (int j = 0; j < nv; j++) adj[i][j] = (i == j) ? 0 : INF;
    for (int i = 0; i < nv; i++) for (int j = 0; j < n_edges[i]; j++) adj[i][edges[i][j]] = 1;
    // Floyd-Warshall.
    for (int k = 0; k < nv; k++)
        for (int i = 0; i < nv; i++)
            for (int j = 0; j < nv; j++)
                if (adj[i][k] + adj[k][j] < adj[i][j]) adj[i][j] = adj[i][k] + adj[k][j];
}

static int useful[MAXV]; // indices of valves with flow > 0
static int n_useful;
static int dist_u[MAXV][MAXV]; // distances among useful valves (via original indices)
static int aa_idx;

// best[mask] = max pressure achievable opening exactly that subset of useful valves.
static long long best[1 << 16];

static void dfs(int cur_valve_idx, int time, int mask, long long score) {
    if (score > best[mask]) best[mask] = score;
    for (int i = 0; i < n_useful; i++) {
        if (mask & (1 << i)) continue;
        int next = useful[i];
        int d = dist_u[cur_valve_idx][next];
        int t2 = time - d - 1;
        if (t2 <= 0) continue;
        dfs(next, t2, mask | (1 << i), score + (long long)flow[next] * t2);
    }
}

// space: O(2^useful)
// time:  O(useful! / smaller)
long long p1(const char *data, size_t n) {
    parse(data, n);
    n_useful = 0;
    for (int i = 0; i < nv; i++) if (flow[i] > 0) useful[n_useful++] = i;
    aa_idx = find_or_add("AA");
    for (int i = 0; i < nv; i++) for (int j = 0; j < nv; j++) dist_u[i][j] = adj[i][j];
    int total = 1 << n_useful;
    for (int i = 0; i < total; i++) best[i] = 0;
    dfs(aa_idx, 30, 0, 0);
    long long mx = 0;
    for (int i = 0; i < total; i++) if (best[i] > mx) mx = best[i];
    return mx;
}

// space: O(2^useful)
// time:  O(useful! + 2^(2*useful))
long long p2(const char *data, size_t n) {
    parse(data, n);
    n_useful = 0;
    for (int i = 0; i < nv; i++) if (flow[i] > 0) useful[n_useful++] = i;
    aa_idx = find_or_add("AA");
    for (int i = 0; i < nv; i++) for (int j = 0; j < nv; j++) dist_u[i][j] = adj[i][j];
    int total = 1 << n_useful;
    for (int i = 0; i < total; i++) best[i] = 0;
    dfs(aa_idx, 26, 0, 0);
    // For each mask, propagate max to supersets (we want best over all subsets).
    // Take max over best[s] for s subset of mask.
    // SOS DP:
    long long *max_sub = malloc(sizeof(long long) * total);
    for (int i = 0; i < total; i++) max_sub[i] = best[i];
    for (int b = 0; b < n_useful; b++) {
        for (int m = 0; m < total; m++) {
            if (m & (1 << b)) {
                if (max_sub[m ^ (1 << b)] > max_sub[m]) max_sub[m] = max_sub[m ^ (1 << b)];
            }
        }
    }
    long long mx = 0;
    int full = total - 1;
    for (int s = 0; s < total; s++) {
        long long v = max_sub[s] + max_sub[full ^ s];
        if (v > mx) mx = v;
    }
    free(max_sub);
    return mx;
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
