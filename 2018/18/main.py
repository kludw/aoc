# https://adventofcode.com/2018/day/18

def step(grid):
    H, W = len(grid), len(grid[0])
    new = [list(row) for row in grid]
    for y in range(H):
        for x in range(W):
            counts = {'.': 0, '|': 0, '#': 0}
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    if dy == 0 and dx == 0: continue
                    ny, nx = y + dy, x + dx
                    if 0 <= ny < H and 0 <= nx < W:
                        counts[grid[ny][nx]] += 1
            cur = grid[y][x]
            if cur == '.' and counts['|'] >= 3: new[y][x] = '|'
            elif cur == '|' and counts['#'] >= 3: new[y][x] = '#'
            elif cur == '#':
                if not (counts['#'] >= 1 and counts['|'] >= 1):
                    new[y][x] = '.'
    return [''.join(row) for row in new]

def value(grid):
    flat = ''.join(grid)
    return flat.count('|') * flat.count('#')

# space: O(W*H)
# time:  O(W*H * minutes)
def p1(data):
    grid = data.split('\n')
    for _ in range(10):
        grid = step(grid)
    return value(grid)

# space: O(W*H * cycle)
# time:  O(W*H * cycle)
def p2(data):
    grid = data.split('\n')
    seen = {}
    for i in range(1_000_000_000):
        key = '\n'.join(grid)
        if key in seen:
            cycle = i - seen[key]
            remaining = (1_000_000_000 - i) % cycle
            for _ in range(remaining):
                grid = step(grid)
            return value(grid)
        seen[key] = i
        grid = step(grid)
    return value(grid)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
