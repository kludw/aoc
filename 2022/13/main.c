// https://adventofcode.com/2022/day/13
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int is_int;
    int val;
    struct Node **kids;
    int n_kids;
    int cap;
} Node;

static Node *new_int(int v) {
    Node *n = calloc(1, sizeof(Node));
    n->is_int = 1; n->val = v;
    return n;
}

static Node *new_list(void) {
    Node *n = calloc(1, sizeof(Node));
    n->is_int = 0;
    return n;
}

static void add_kid(Node *parent, Node *kid) {
    if (parent->n_kids == parent->cap) {
        parent->cap = parent->cap ? parent->cap * 2 : 4;
        parent->kids = realloc(parent->kids, sizeof(Node *) * parent->cap);
    }
    parent->kids[parent->n_kids++] = kid;
}

static void free_node(Node *n) {
    if (!n->is_int) {
        for (int i = 0; i < n->n_kids; i++) free_node(n->kids[i]);
        free(n->kids);
    }
    free(n);
}

static Node *parse_node(const char **p) {
    if (**p == '[') {
        (*p)++;
        Node *l = new_list();
        while (**p != ']') {
            add_kid(l, parse_node(p));
            if (**p == ',') (*p)++;
        }
        (*p)++;
        return l;
    }
    int v = 0;
    while (**p >= '0' && **p <= '9') v = v * 10 + (*(*p)++ - '0');
    return new_int(v);
}

// -1 if a<b, 0 equal, 1 if a>b.
static int cmp(Node *a, Node *b) {
    if (a->is_int && b->is_int) return (a->val > b->val) - (a->val < b->val);
    if (a->is_int) {
        Node tmp_list = {0, 0, NULL, 1, 1};
        Node *ka[1] = {a};
        tmp_list.kids = ka;
        return cmp(&tmp_list, b);
    }
    if (b->is_int) {
        Node tmp_list = {0, 0, NULL, 1, 1};
        Node *kb[1] = {b};
        tmp_list.kids = kb;
        return cmp(a, &tmp_list);
    }
    int n = a->n_kids < b->n_kids ? a->n_kids : b->n_kids;
    for (int i = 0; i < n; i++) {
        int c = cmp(a->kids[i], b->kids[i]);
        if (c != 0) return c;
    }
    return (a->n_kids > b->n_kids) - (a->n_kids < b->n_kids);
}

static int collect_packets(const char *data, Node ***out) {
    int n = 0, cap = 16;
    Node **arr = malloc(sizeof(Node *) * cap);
    const char *p = data;
    while (*p) {
        if (*p == '[') {
            if (n == cap) { cap *= 2; arr = realloc(arr, sizeof(Node *) * cap); }
            const char *q = p;
            arr[n++] = parse_node(&q);
            p = q;
        } else p++;
    }
    *out = arr;
    return n;
}

// space: O(input)
// time:  O(input)
long long p1(const char *data, size_t n) {
    (void)n;
    Node **packets;
    int np = collect_packets(data, &packets);
    long long sum = 0;
    for (int i = 0; i < np; i += 2) {
        if (cmp(packets[i], packets[i + 1]) < 0) sum += i / 2 + 1;
    }
    for (int i = 0; i < np; i++) free_node(packets[i]);
    free(packets);
    return sum;
}

static Node **g_packets;
static int cmp_qsort(const void *a, const void *b) {
    Node *na = *(Node *const *)a, *nb = *(Node *const *)b;
    return cmp(na, nb);
}

// space: O(input)
// time:  O(n log n)
long long p2(const char *data, size_t n) {
    (void)n;
    Node **packets;
    int np = collect_packets(data, &packets);
    Node **all = malloc(sizeof(Node *) * (np + 2));
    memcpy(all, packets, sizeof(Node *) * np);
    const char *d2 = "[[2]]", *d6 = "[[6]]";
    Node *div2 = parse_node(&d2);
    Node *div6 = parse_node(&d6);
    all[np] = div2;
    all[np + 1] = div6;
    qsort(all, np + 2, sizeof(Node *), cmp_qsort);
    long long pos2 = 0, pos6 = 0;
    for (int i = 0; i < np + 2; i++) {
        if (all[i] == div2) pos2 = i + 1;
        if (all[i] == div6) pos6 = i + 1;
    }
    for (int i = 0; i < np; i++) free_node(packets[i]);
    free_node(div2); free_node(div6);
    free(packets); free(all);
    return pos2 * pos6;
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
