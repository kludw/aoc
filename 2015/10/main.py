# https://adventofcode.com/2015/day/10

from itertools import groupby

def step(s):
    return ''.join(f'{sum(1 for _ in g)}{k}' for k, g in groupby(s))

def iterate(s, n):
    for _ in range(n):
        s = step(s)
    return len(s)

# space: O(L) L = result length (~1.3^n)
# time:  O(L)
def p1(data):
    return iterate(data, 40)

# space: O(L)
# time:  O(L)
def p2(data):
    return iterate(data, 50)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
