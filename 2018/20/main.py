# https://adventofcode.com/2018/day/20

from collections import defaultdict, deque

DIRS = {'N': (0, -1), 'S': (0, 1), 'E': (1, 0), 'W': (-1, 0)}

def build(data):
    """Walk the regex with a stack to record edges."""
    edges = defaultdict(set)
    stack = []
    x, y = 0, 0
    sx, sy = 0, 0
    for c in data:
        if c == '(':
            stack.append((x, y))
        elif c == ')':
            x, y = stack.pop()
        elif c == '|':
            x, y = stack[-1]
        elif c in DIRS:
            dx, dy = DIRS[c]
            nx, ny = x + dx, y + dy
            edges[(x, y)].add((nx, ny))
            edges[(nx, ny)].add((x, y))
            x, y = nx, ny
    return edges

def distances(edges):
    dist = {(0, 0): 0}
    q = deque([(0, 0)])
    while q:
        cur = q.popleft()
        for n in edges[cur]:
            if n not in dist:
                dist[n] = dist[cur] + 1
                q.append(n)
    return dist

# space: O(rooms)
# time:  O(rooms)
def p1(data):
    return max(distances(build(data[1:-1])).values())

# space: O(rooms)
# time:  O(rooms)
def p2(data):
    return sum(1 for d in distances(build(data[1:-1])).values() if d >= 1000)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
