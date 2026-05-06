// https://adventofcode.com/2022/day/2
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// space: O(1)
// time:  O(n)
long long p1(const char *data, size_t n) {
    long long score = 0;
    for (size_t i = 0; i + 2 < n + 1; i += 4) {
        int opp = data[i] - 'A';
        int me = data[i + 2] - 'X';
        int outcome = ((me - opp + 4) % 3) * 3; // 0/3/6
        score += (me + 1) + outcome;
    }
    return score;
}

// space: O(1)
// time:  O(n)
long long p2(const char *data, size_t n) {
    long long score = 0;
    for (size_t i = 0; i + 2 < n + 1; i += 4) {
        int opp = data[i] - 'A';
        int outcome = data[i + 2] - 'X'; // 0=lose, 1=draw, 2=win
        int me = (opp + outcome + 2) % 3;
        score += (me + 1) + outcome * 3;
    }
    return score;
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
