# https://adventofcode.com/2015/day/17

from itertools import combinations

TARGET = 150

def combos(data):
    sizes = [int(x) for x in data.splitlines()]
    for r in range(1, len(sizes) + 1):
        for c in combinations(sizes, r):
            if sum(c) == TARGET:
                yield r

# space: O(2^n)
# time:  O(2^n)
def p1(data):
    return sum(1 for _ in combos(data))

# space: O(2^n)
# time:  O(2^n)
def p2(data):
    counts = list(combos(data))
    m = min(counts)
    return counts.count(m)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
