# https://adventofcode.com/2015/day/24

from itertools import combinations
from math import prod

def best_qe(data, groups):
    weights = sorted([int(x) for x in data.splitlines()], reverse=True)
    target = sum(weights) // groups
    for size in range(1, len(weights)):
        qes = [prod(c) for c in combinations(weights, size) if sum(c) == target]
        if qes:
            return min(qes)

# space: O(C(n,k))
# time:  O(C(n,k))
def p1(data):
    return best_qe(data, 3)

# space: O(C(n,k))
# time:  O(C(n,k))
def p2(data):
    return best_qe(data, 4)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
