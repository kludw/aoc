# https://adventofcode.com/2018/day/25

# space: O(n)
# time:  O(n^2 * alpha)
def p1(data):
    points = [tuple(int(x) for x in line.split(',')) for line in data.splitlines()]
    parent = list(range(len(points)))
    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    def union(a, b):
        ra, rb = find(a), find(b)
        if ra != rb:
            parent[ra] = rb
    for i in range(len(points)):
        for j in range(i + 1, len(points)):
            d = sum(abs(points[i][k] - points[j][k]) for k in range(4))
            if d <= 3:
                union(i, j)
    return len({find(i) for i in range(len(points))})

# Day 25 only has part 1.
def p2(_data): return None

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
