# https://adventofcode.com/2018/day/6

from collections import Counter

def parse(data):
    return [tuple(map(int, line.split(', '))) for line in data.splitlines()]

# space: O(area)
# time:  O(area * n)
def p1(data):
    pts = parse(data)
    minX = min(x for x, _ in pts); maxX = max(x for x, _ in pts)
    minY = min(y for _, y in pts); maxY = max(y for _, y in pts)
    counts = Counter()
    infinite = set()
    for x in range(minX, maxX + 1):
        for y in range(minY, maxY + 1):
            ds = sorted((abs(x-px)+abs(y-py), i) for i, (px, py) in enumerate(pts))
            if ds[0][0] == ds[1][0]:
                continue
            owner = ds[0][1]
            counts[owner] += 1
            if x in (minX, maxX) or y in (minY, maxY):
                infinite.add(owner)
    return max(c for i, c in counts.items() if i not in infinite)

# space: O(1)
# time:  O(area * n)
def p2(data):
    pts = parse(data)
    minX = min(x for x, _ in pts); maxX = max(x for x, _ in pts)
    minY = min(y for _, y in pts); maxY = max(y for _, y in pts)
    LIMIT = 10000
    count = 0
    for x in range(minX, maxX + 1):
        for y in range(minY, maxY + 1):
            if sum(abs(x-px)+abs(y-py) for px, py in pts) < LIMIT:
                count += 1
    return count

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
