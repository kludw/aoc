# https://adventofcode.com/2018/day/10

import re

def parse(data):
    points = []
    for line in data.splitlines():
        nums = list(map(int, re.findall(r'-?\d+', line)))
        points.append(nums)  # [x, y, vx, vy]
    return points

def converge(data):
    points = parse(data)
    last_area = float('inf')
    t = 0
    while True:
        # advance one step
        for p in points:
            p[0] += p[2]; p[1] += p[3]
        xs = [p[0] for p in points]; ys = [p[1] for p in points]
        area = (max(xs) - min(xs)) * (max(ys) - min(ys))
        if area > last_area:
            # rewind one step and stop
            for p in points:
                p[0] -= p[2]; p[1] -= p[3]
            return points, t
        last_area = area
        t += 1

def render(points):
    xs = [p[0] for p in points]; ys = [p[1] for p in points]
    minX, maxX = min(xs), max(xs)
    minY, maxY = min(ys), max(ys)
    grid = [[' '] * (maxX - minX + 1) for _ in range(maxY - minY + 1)]
    for x, y, *_ in points:
        grid[y - minY][x - minX] = '#'
    return '\n' + '\n'.join(''.join(row) for row in grid)

# space: O(n)
# time:  O(t)
def p1(data):
    points, _ = converge(data)
    return render(points)

# space: O(n)
# time:  O(t)
def p2(data):
    _, t = converge(data)
    return t

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
