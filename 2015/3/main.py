# https://adventofcode.com/2015/day/3

DIRS = {'^': (0, 1), 'v': (0, -1), '>': (1, 0), '<': (-1, 0)}

# space: O(n)
# time:  O(n)
def p1(data):
    x, y = 0, 0
    visited = {(0, 0)}
    for c in data:
        dx, dy = DIRS[c]
        x, y = x + dx, y + dy
        visited.add((x, y))
    return len(visited)

# space: O(n)
# time:  O(n)
def p2(data):
    pos = [(0, 0), (0, 0)]
    visited = {(0, 0)}
    for i, c in enumerate(data):
        dx, dy = DIRS[c]
        x, y = pos[i % 2]
        pos[i % 2] = (x + dx, y + dy)
        visited.add(pos[i % 2])
    return len(visited)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
