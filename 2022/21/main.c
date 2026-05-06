// https://adventofcode.com/2022/day/21
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Names are 4 lowercase chars: encode as int = base-26 number.
typedef struct {
    int name;
    int is_num;
    long long val;
    int left, right;
    char op;
} Monkey;

#define MAXM 4096
static Monkey monkeys[MAXM];
static int n_monkeys;

static int encode(const char *s) {
    return (s[0] << 24) | (s[1] << 16) | (s[2] << 8) | s[3];
}

static int find_idx(int name) {
    for (int i = 0; i < n_monkeys; i++) if (monkeys[i].name == name) return i;
    return -1;
}

static void parse(const char *data, size_t n) {
    n_monkeys = 0;
    const char *p = data, *end = data + n;
    while (p < end) {
        const char *nl = strchr(p, '\n');
        if (!nl) nl = end;
        Monkey *m = &monkeys[n_monkeys++];
        m->name = encode(p);
        m->is_num = 0;
        if (p[6] >= '0' && p[6] <= '9') {
            m->is_num = 1;
            m->val = atoll(p + 6);
        } else {
            // "abcd op efgh" at offset 6
            int l = encode(p + 6);
            char op = p[11];
            int r = encode(p + 13);
            m->left = l;
            m->right = r;
            m->op = op;
        }
        p = (nl < end) ? nl + 1 : end;
    }
    // Resolve left/right name to indices.
    for (int i = 0; i < n_monkeys; i++) {
        if (!monkeys[i].is_num) {
            monkeys[i].left = find_idx(monkeys[i].left);
            monkeys[i].right = find_idx(monkeys[i].right);
        }
    }
}

static long long eval(int idx) {
    Monkey *m = &monkeys[idx];
    if (m->is_num) return m->val;
    long long l = eval(m->left), r = eval(m->right);
    switch (m->op) {
        case '+': return l + r;
        case '-': return l - r;
        case '*': return l * r;
        case '/': return l / r;
    }
    return 0;
}

// Returns 1 if subtree at idx contains humn.
static int contains_humn(int idx, int humn_idx) {
    if (idx == humn_idx) return 1;
    if (monkeys[idx].is_num) return 0;
    return contains_humn(monkeys[idx].left, humn_idx) || contains_humn(monkeys[idx].right, humn_idx);
}

// Solve for humn so that subtree at idx equals target.
static long long solve(int idx, long long target, int humn_idx) {
    if (idx == humn_idx) return target;
    Monkey *m = &monkeys[idx];
    int left_has = contains_humn(m->left, humn_idx);
    long long other = eval(left_has ? m->right : m->left);
    long long new_target = 0;
    switch (m->op) {
        case '+': new_target = target - other; break;
        case '*': new_target = target / other; break;
        case '-': new_target = left_has ? target + other : other - target; break;
        case '/': new_target = left_has ? target * other : other / target; break;
    }
    return solve(left_has ? m->left : m->right, new_target, humn_idx);
}

// space: O(N)
// time:  O(N)
long long p1(const char *data, size_t n) {
    parse(data, n);
    return eval(find_idx(encode("root")));
}

// space: O(N)
// time:  O(N^2) (because contains_humn in solve)
long long p2(const char *data, size_t n) {
    parse(data, n);
    int root = find_idx(encode("root"));
    int humn = find_idx(encode("humn"));
    int left_has = contains_humn(monkeys[root].left, humn);
    long long target = eval(left_has ? monkeys[root].right : monkeys[root].left);
    return solve(left_has ? monkeys[root].left : monkeys[root].right, target, humn);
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
