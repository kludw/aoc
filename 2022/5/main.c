// https://adventofcode.com/2022/day/5
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXSTACKS 16
#define MAXDEPTH 128

typedef struct {
    char items[MAXSTACKS][MAXDEPTH];
    int top[MAXSTACKS];
    int n_stacks;
} Stacks;

static void parse(const char *data, size_t n, Stacks *s, const char **moves_start) {
    // Find first blank line.
    const char *p = data, *end = data + n;
    const char *blank = strstr(data, "\n\n");
    if (!blank) blank = end;
    // Lines of the stack diagram, top to bottom.
    const char *lines[MAXDEPTH];
    int line_count = 0;
    const char *q = data;
    while (q < blank) {
        lines[line_count++] = q;
        const char *nl = strchr(q, '\n');
        if (!nl || nl >= blank) break;
        q = nl + 1;
    }
    // Last line is the stack numbers, parse number of stacks from line length.
    // Each stack column is at position 1 + 4 * (stack_index).
    // Determine n_stacks from last line.
    const char *num_line = lines[line_count - 1];
    const char *nl = strchr(num_line, '\n');
    int line_len = nl ? (int)(nl - num_line) : 0;
    s->n_stacks = (line_len + 1) / 4;
    for (int i = 0; i < s->n_stacks; i++) s->top[i] = 0;
    // Read stack contents from bottom up (lines from line_count-2 down to 0).
    for (int li = line_count - 2; li >= 0; li--) {
        for (int st = 0; st < s->n_stacks; st++) {
            int col = 1 + 4 * st;
            char c = lines[li][col];
            if (c >= 'A' && c <= 'Z') {
                s->items[st][s->top[st]++] = c;
            }
        }
    }
    *moves_start = blank + 2;
    (void)p; (void)end;
}

// space: O(stacks*depth)
// time:  O(moves*max_count)
static void solve(const char *data, size_t n, int part, char *out) {
    Stacks s;
    const char *moves;
    parse(data, n, &s, &moves);
    const char *p = moves, *end = data + n;
    while (p < end) {
        int count, from, to;
        if (sscanf(p, "move %d from %d to %d", &count, &from, &to) == 3) {
            from--; to--;
            if (part == 1) {
                for (int i = 0; i < count; i++) {
                    s.items[to][s.top[to]++] = s.items[from][--s.top[from]];
                }
            } else {
                int new_top = s.top[from] - count;
                for (int i = 0; i < count; i++) {
                    s.items[to][s.top[to]++] = s.items[from][new_top + i];
                }
                s.top[from] = new_top;
            }
        }
        const char *nl = strchr(p, '\n');
        p = nl ? nl + 1 : end;
    }
    for (int i = 0; i < s.n_stacks; i++) {
        out[i] = s.top[i] > 0 ? s.items[i][s.top[i] - 1] : ' ';
    }
    out[s.n_stacks] = '\0';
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
    char out[MAXSTACKS + 1];
    solve(data, sz, 1, out);
    printf("1: %s\n", out);
    solve(data, sz, 2, out);
    printf("2: %s\n", out);
    free(data);
    return 0;
}
