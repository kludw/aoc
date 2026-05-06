// https://adventofcode.com/2022/day/17
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Rocks as 4-row masks (bit 0 = leftmost in chamber coord). Stored bottom row first.
static const unsigned char ROCKS[5][4] = {
    {0x1E, 0x00, 0x00, 0x00}, // horizontal: ####    (4 bits set in cols 1-4 from left = bits 1,2,3,4 in 7-wide)
    {0x08, 0x1C, 0x08, 0x00}, // plus: .#. / ### / .#.   (cols 3 only / 2,3,4 / 3 only) wait depends
    {0x1C, 0x10, 0x10, 0x00}, // L: ### / ..# / ..#  -- bottom is ###(cols 2,3,4), then col 4
    {0x10, 0x10, 0x10, 0x10}, // vertical: # in col 2 (bit 4) for 4 rows? Actually col 2 from left.
    {0x18, 0x18, 0x00, 0x00}  // square: 2x2 in cols 2,3
};

// Wait, let me think about positioning. Rock appears with left edge 2 from left wall.
// Chamber is 7 wide (cols 0-6). Rock appears with left at col 2.
// Bit positions: bit 0 = col 0, bit 6 = col 6.
//
// Horizontal: 4 wide, occupies cols 2,3,4,5. Mask = bits 2,3,4,5 set = 0b0111100 = 0x3C.
// Plus: 3 wide, cols 2,3,4. Bottom row = col 3 = bit 3 = 0x08.
//   Middle row = bits 2,3,4 = 0x1C.
//   Top row = bit 3 = 0x08.
// L: 3 wide, cols 2,3,4. Bottom = bits 2,3,4 = 0x1C.
//   Middle = bit 4 = 0x10.
//   Top = bit 4 = 0x10.
// Vertical: 1 wide, col 2. Each row = bit 2 = 0x04.
// Square: 2 wide, cols 2,3. Each row = bits 2,3 = 0x0C.

static const unsigned char ROCK_SHAPES[5][4] = {
    {0x3C, 0x00, 0x00, 0x00},
    {0x08, 0x1C, 0x08, 0x00},
    {0x1C, 0x10, 0x10, 0x00},
    {0x04, 0x04, 0x04, 0x04},
    {0x0C, 0x0C, 0x00, 0x00}
};
static const int ROCK_HEIGHT[5] = {1, 3, 3, 4, 2};

#define MAX_HEIGHT 100000
static unsigned char chamber[MAX_HEIGHT];

// Try to apply jet to rock at given y. Modifies rock_rows in-place if it can move.
// rock_rows: 4 bytes representing rock at current x offset (already shifted to absolute cols).
static int can_place(const unsigned char *rock_rows, int rh, int y) {
    for (int i = 0; i < rh; i++) {
        if (chamber[y + i] & rock_rows[i]) return 0;
    }
    return 1;
}

// Shift rock_rows left or right; returns 1 if successful (no wall/rock collision).
static int try_shift(unsigned char *rock_rows, int rh, int y, int dir) {
    unsigned char shifted[4];
    for (int i = 0; i < rh; i++) {
        if (dir < 0) { // left
            if (rock_rows[i] & 0x01) return 0; // would hit left wall
            shifted[i] = rock_rows[i] >> 1;
        } else {
            if (rock_rows[i] & 0x40) return 0; // would hit right wall (bit 6)
            shifted[i] = rock_rows[i] << 1;
        }
    }
    if (!can_place(shifted, rh, y)) return 0;
    for (int i = 0; i < rh; i++) rock_rows[i] = shifted[i];
    return 1;
}

// Drops a rock; returns new top height.
static int drop_rock(int rock_idx, int *jet_idx, const char *jets, int jets_len, int top) {
    unsigned char rock_rows[4];
    int rh = ROCK_HEIGHT[rock_idx];
    for (int i = 0; i < rh; i++) rock_rows[i] = ROCK_SHAPES[rock_idx][i];
    int y = top + 3; // bottom of rock starts 3 above top
    while (1) {
        char j = jets[*jet_idx];
        *jet_idx = (*jet_idx + 1) % jets_len;
        try_shift(rock_rows, rh, y, j == '<' ? -1 : 1);
        if (y == 0) break;
        if (!can_place(rock_rows, rh, y - 1)) break;
        y--;
    }
    for (int i = 0; i < rh; i++) chamber[y + i] |= rock_rows[i];
    int new_top = top;
    if (y + rh > new_top) new_top = y + rh;
    return new_top;
}

// space: O(rocks)
// time:  O(rocks)
long long p1(const char *data, size_t n) {
    memset(chamber, 0, sizeof(chamber));
    int jet_idx = 0;
    int top = 0;
    for (int i = 0; i < 2022; i++) {
        top = drop_rock(i % 5, &jet_idx, data, n, top);
    }
    return top;
}

// space: O(states)
// time:  O(rocks until cycle)
long long p2(const char *data, size_t n) {
    memset(chamber, 0, sizeof(chamber));
    int jet_idx = 0;
    int top = 0;
    long long target = 1000000000000LL;
    // State map: encode (rock_idx, jet_idx, top 30 row signature) → (rock_count, top).
    // Use a simple hash table with linear probing.
    #define HSIZE (1 << 20)
    typedef struct { unsigned long long key; long long rock_count; long long top; int used; } Entry;
    Entry *table = calloc(HSIZE, sizeof(Entry));
    long long extra = 0;
    int cycle_found = 0;
    for (long long i = 0; i < target; i++) {
        top = drop_rock(i % 5, &jet_idx, data, n, top);
        if (!cycle_found && top >= 30) {
            unsigned long long key = (unsigned long long)(i % 5) | ((unsigned long long)jet_idx << 4);
            for (int k = 0; k < 30; k++) {
                key = key * 257ULL + chamber[top - 1 - k];
            }
            unsigned int h = (unsigned int)(key * 2654435769u) & (HSIZE - 1);
            while (table[h].used && table[h].key != key) h = (h + 1) & (HSIZE - 1);
            if (table[h].used) {
                long long cycle_len = i - table[h].rock_count;
                long long cycle_top = top - table[h].top;
                long long remaining = target - 1 - i;
                long long n_cycles = remaining / cycle_len;
                extra = n_cycles * cycle_top;
                i += n_cycles * cycle_len;
                cycle_found = 1;
            } else {
                table[h].used = 1;
                table[h].key = key;
                table[h].rock_count = i;
                table[h].top = top;
            }
        }
    }
    free(table);
    return top + extra;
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
