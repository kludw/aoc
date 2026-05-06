# https://adventofcode.com/2018/day/2

from collections import Counter

# space: O(n*m)
# time:  O(n*m)
def p1(data):
    twos = threes = 0
    for line in data.splitlines():
        c = set(Counter(line).values())
        if 2 in c: twos += 1
        if 3 in c: threes += 1
    return twos * threes

# space: O(n*m)
# time:  O(n^2 * m)
def p2(data):
    lines = data.splitlines()
    for i, a in enumerate(lines):
        for b in lines[i+1:]:
            common = ''.join(x for x, y in zip(a, b) if x == y)
            if len(common) == len(a) - 1:
                return common

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
