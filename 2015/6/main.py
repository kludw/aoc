# https://adventofcode.com/2015/day/6

import re

LINE = re.compile(r'(turn on|turn off|toggle) (\d+),(\d+) through (\d+),(\d+)')

def parse(data):
    for line in data.splitlines():
        m = LINE.match(line)
        op, x1, y1, x2, y2 = m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4)), int(m.group(5))
        yield op, x1, y1, x2, y2

# space: O(g) g = grid size = 1_000_000
# time:  O(n*r) r = avg rect size
def p1(data):
    grid = [[False] * 1000 for _ in range(1000)]
    for op, x1, y1, x2, y2 in parse(data):
        for x in range(x1, x2 + 1):
            for y in range(y1, y2 + 1):
                if op == 'turn on':
                    grid[x][y] = True
                elif op == 'turn off':
                    grid[x][y] = False
                else:
                    grid[x][y] = not grid[x][y]
    return sum(sum(row) for row in grid)

# space: O(g)
# time:  O(n*r)
def p2(data):
    grid = [[0] * 1000 for _ in range(1000)]
    for op, x1, y1, x2, y2 in parse(data):
        d = 1 if op == 'turn on' else -1 if op == 'turn off' else 2
        for x in range(x1, x2 + 1):
            for y in range(y1, y2 + 1):
                grid[x][y] = max(0, grid[x][y] + d)
    return sum(sum(row) for row in grid)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
