# https://adventofcode.com/2015/day/25

import re

# space: O(1)
# time:  O(idx) but fast modular exponentiation gives O(log idx)
def p1(data):
    row, col = map(int, re.findall(r'\d+', data))
    # diagonal index: code at (row, col) is the n-th code where
    # n = (row + col - 2) * (row + col - 1) / 2 + col
    diag = row + col - 1
    idx = diag * (diag - 1) // 2 + col
    # code = 20151125 * 252533^(idx-1) mod 33554393
    return 20151125 * pow(252533, idx - 1, 33554393) % 33554393

# Day 25 has no part 2 — it unlocks once all other days are complete.
def p2(data):
    return None

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
