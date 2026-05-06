# https://adventofcode.com/2015/day/14

TIME = 2503

def parse(data):
    deer = []
    for line in data.splitlines():
        parts = line.split()
        speed, fly, rest = int(parts[3]), int(parts[6]), int(parts[-2])
        deer.append((speed, fly, rest))
    return deer

def distance(speed, fly, rest, t):
    cycle = fly + rest
    full = t // cycle
    leftover = min(t - full * cycle, fly)
    return (full * fly + leftover) * speed

# space: O(n)
# time:  O(n)
def p1(data):
    return max(distance(s, f, r, TIME) for s, f, r in parse(data))

# space: O(n)
# time:  O(n * t)
def p2(data):
    deer = parse(data)
    points = [0] * len(deer)
    for t in range(1, TIME + 1):
        dists = [distance(s, f, r, t) for s, f, r in deer]
        lead = max(dists)
        for i, d in enumerate(dists):
            if d == lead:
                points[i] += 1
    return max(points)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
