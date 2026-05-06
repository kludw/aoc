# https://adventofcode.com/2015/day/9

from itertools import permutations

def parse(data):
    dist = {}
    cities = set()
    for line in data.splitlines():
        a, _, b, _, d = line.split()
        dist[(a, b)] = dist[(b, a)] = int(d)
        cities.update([a, b])
    return cities, dist

def routes(data):
    cities, dist = parse(data)
    for perm in permutations(cities):
        yield sum(dist[(perm[i], perm[i+1])] for i in range(len(perm) - 1))

# space: O(n!)
# time:  O(n! * n)
def p1(data):
    return min(routes(data))

# space: O(n!)
# time:  O(n! * n)
def p2(data):
    return max(routes(data))

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
