# https://adventofcode.com/2015/day/18

STEPS = 100

def parse(data):
    return [[c == '#' for c in row] for row in data.splitlines()]

def step(grid, stuck_corners=False):
    n = len(grid)
    new = [[False] * n for _ in range(n)]
    for r in range(n):
        for c in range(n):
            on = sum(
                grid[rr][cc]
                for rr in range(max(0, r-1), min(n, r+2))
                for cc in range(max(0, c-1), min(n, c+2))
                if (rr, cc) != (r, c)
            )
            if grid[r][c]:
                new[r][c] = on in (2, 3)
            else:
                new[r][c] = on == 3
    if stuck_corners:
        for r, c in [(0, 0), (0, n-1), (n-1, 0), (n-1, n-1)]:
            new[r][c] = True
    return new

def run(data, stuck_corners=False):
    grid = parse(data)
    n = len(grid)
    if stuck_corners:
        for r, c in [(0, 0), (0, n-1), (n-1, 0), (n-1, n-1)]:
            grid[r][c] = True
    for _ in range(STEPS):
        grid = step(grid, stuck_corners)
    return sum(sum(row) for row in grid)

# space: O(n^2)
# time:  O(steps * n^2)
def p1(data):
    return run(data)

# space: O(n^2)
# time:  O(steps * n^2)
def p2(data):
    return run(data, stuck_corners=True)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
