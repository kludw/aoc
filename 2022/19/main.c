// https://adventofcode.com/2022/day/19
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Resources/robots indexed: 0=ore, 1=clay, 2=obsidian, 3=geode.
typedef struct {
    int id;
    int cost[4][4]; // cost[robot_type][resource]
    int max_cost[3]; // max cost for ore, clay, obsidian
} Blueprint;

static int parse(const char *data, Blueprint *bps) {
    int n = 0;
    const char *p = data;
    while (*p) {
        Blueprint *b = &bps[n];
        memset(b->cost, 0, sizeof(b->cost));
        int id, oo, co, oo2, oc, ob, og;
        if (sscanf(p, "Blueprint %d: Each ore robot costs %d ore. Each clay robot costs %d ore. "
                       "Each obsidian robot costs %d ore and %d clay. "
                       "Each geode robot costs %d ore and %d obsidian.",
                   &id, &oo, &co, &oo2, &oc, &ob, &og) == 7) {
            b->id = id;
            b->cost[0][0] = oo;
            b->cost[1][0] = co;
            b->cost[2][0] = oo2; b->cost[2][1] = oc;
            b->cost[3][0] = ob;  b->cost[3][2] = og;
            for (int r = 0; r < 3; r++) b->max_cost[r] = 0;
            for (int t = 0; t < 4; t++) for (int r = 0; r < 3; r++)
                if (b->cost[t][r] > b->max_cost[r]) b->max_cost[r] = b->cost[t][r];
            n++;
            const char *nl = strchr(p, '\n');
            if (!nl) break;
            p = nl + 1;
        } else break;
    }
    return n;
}

static int best;

static void dfs(const Blueprint *b, int time_left, int *res, int *bots) {
    int proj = res[3] + bots[3] * time_left;
    int upper = proj + time_left * (time_left - 1) / 2;
    if (upper <= best) return;
    if (proj > best) best = proj;
    if (time_left == 0) return;
    // Try building each type of robot.
    for (int t = 0; t < 4; t++) {
        // Don't build more than max needed of ore/clay/obsidian bots.
        if (t < 3 && bots[t] >= b->max_cost[t]) continue;
        // Compute time until we can build robot t.
        int wait = 0;
        int feasible = 1;
        for (int r = 0; r < 3; r++) {
            int c = b->cost[t][r];
            if (c == 0) continue;
            if (bots[r] == 0) { feasible = 0; break; }
            int need = c - res[r];
            if (need <= 0) continue;
            int w = (need + bots[r] - 1) / bots[r];
            if (w > wait) wait = w;
        }
        if (!feasible) continue;
        int total_wait = wait + 1;
        if (total_wait >= time_left) continue;
        int new_res[4], new_bots[4];
        for (int r = 0; r < 4; r++) {
            new_res[r] = res[r] + bots[r] * total_wait;
            new_bots[r] = bots[r];
        }
        for (int r = 0; r < 4; r++) new_res[r] -= b->cost[t][r];
        new_bots[t]++;
        dfs(b, time_left - total_wait, new_res, new_bots);
    }
    // Or just sit and accumulate (the proj check above handles this).
}

static int solve_blueprint(const Blueprint *b, int time_limit) {
    int res[4] = {0, 0, 0, 0};
    int bots[4] = {1, 0, 0, 0};
    best = 0;
    dfs(b, time_limit, res, bots);
    return best;
}

// space: O(N)
// time:  O(N * search)
long long p1(const char *data, size_t n) {
    Blueprint bps[64];
    int nb = parse(data, bps);
    long long total = 0;
    for (int i = 0; i < nb; i++) {
        int g = solve_blueprint(&bps[i], 24);
        total += (long long)bps[i].id * g;
    }
    return total;
}

// space: O(N)
// time:  O(N * search)
long long p2(const char *data, size_t n) {
    Blueprint bps[64];
    int nb = parse(data, bps);
    long long product = 1;
    int limit = nb < 3 ? nb : 3;
    for (int i = 0; i < limit; i++) {
        int g = solve_blueprint(&bps[i], 32);
        product *= g;
    }
    return product;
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
