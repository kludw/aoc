# https://adventofcode.com/2018/day/17

import re
import sys
sys.setrecursionlimit(20000)

def parse(data):
    clay = set()
    for line in data.splitlines():
        nums = list(map(int, re.findall(r'\d+', line)))
        if line.startswith('x'):
            x, y1, y2 = nums
            for y in range(y1, y2 + 1):
                clay.add((x, y))
        else:
            y, x1, x2 = nums
            for x in range(x1, x2 + 1):
                clay.add((x, y))
    return clay

def simulate(data):
    clay = parse(data)
    minY = min(y for _, y in clay)
    maxY = max(y for _, y in clay)
    grid = {p: '#' for p in clay}

    def fill(x, y):
        if y > maxY:
            return False  # water flows out
        if (x, y) in grid:
            cell = grid[(x, y)]
            if cell == '#' or cell == '~':
                return True  # supported
            return False  # already settled flow
        grid[(x, y)] = '|'
        # Try to fall down
        if not fill(x, y + 1):
            return False
        # Spread left and right
        left_x = x
        while (left_x - 1, y) not in grid or grid[(left_x - 1, y)] != '#':
            if (left_x - 1, y + 1) not in grid or grid[(left_x - 1, y + 1)] not in ('#', '~'):
                # need to fill below before we can stand on it
                if not fill(left_x - 1, y):
                    grid[(left_x - 1, y)] = '|'
                    left_x -= 1
                    break
                else:
                    left_x -= 1
            else:
                left_x -= 1
                grid[(left_x, y)] = '|'
        right_x = x
        while (right_x + 1, y) not in grid or grid[(right_x + 1, y)] != '#':
            if (right_x + 1, y + 1) not in grid or grid[(right_x + 1, y + 1)] not in ('#', '~'):
                if not fill(right_x + 1, y):
                    grid[(right_x + 1, y)] = '|'
                    right_x += 1
                    break
                else:
                    right_x += 1
            else:
                right_x += 1
                grid[(right_x, y)] = '|'

        # Check if both ends are walls (#)
        left_blocked = (left_x - 1, y) in grid and grid[(left_x - 1, y)] == '#'
        right_blocked = (right_x + 1, y) in grid and grid[(right_x + 1, y)] == '#'
        if left_blocked and right_blocked:
            for fx in range(left_x, right_x + 1):
                grid[(fx, y)] = '~'
            return True
        return False

    fill(500, 1)
    # Count cells with y in [minY, maxY] that have water
    wet = sum(1 for (x, y), c in grid.items() if minY <= y <= maxY and c in ('|', '~'))
    settled = sum(1 for (x, y), c in grid.items() if minY <= y <= maxY and c == '~')
    return wet, settled

# space: O(grid)
# time:  O(grid)
def p1(data):
    return simulate(data)[0]

# space: O(grid)
# time:  O(grid)
def p2(data):
    return simulate(data)[1]

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
