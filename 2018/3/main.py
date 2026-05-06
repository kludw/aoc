# https://adventofcode.com/2018/day/3

import re
from collections import defaultdict

def parse(data):
    for line in data.splitlines():
        m = re.match(r'#(\d+) @ (\d+),(\d+): (\d+)x(\d+)', line)
        yield int(m.group(1)), int(m.group(2)), int(m.group(3)), int(m.group(4)), int(m.group(5))

def fill(data):
    grid = defaultdict(list)
    for cid, x, y, w, h in parse(data):
        for dx in range(w):
            for dy in range(h):
                grid[(x+dx, y+dy)].append(cid)
    return grid

# space: O(area)
# time:  O(n * area)
def p1(data):
    return sum(1 for v in fill(data).values() if len(v) >= 2)

# space: O(area)
# time:  O(n * area)
def p2(data):
    grid = fill(data)
    overlapped = set()
    all_ids = set()
    for ids in grid.values():
        all_ids.update(ids)
        if len(ids) >= 2:
            overlapped.update(ids)
    return (all_ids - overlapped).pop()

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
