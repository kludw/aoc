# https://adventofcode.com/2015/day/13

from itertools import permutations

def parse(data):
    happy = {}
    people = set()
    for line in data.splitlines():
        parts = line.rstrip('.').split()
        a, sign, n, b = parts[0], parts[2], int(parts[3]), parts[-1]
        happy[(a, b)] = n if sign == 'gain' else -n
        people.add(a)
    return people, happy

def best(people, happy):
    fixed = next(iter(people))
    rest = people - {fixed}
    return max(
        sum(happy[(p[i], p[(i+1) % len(p)])] + happy[(p[(i+1) % len(p)], p[i])] for i in range(len(p)))
        for perm in permutations(rest)
        for p in [(fixed,) + perm]
    )

# space: O(n!)
# time:  O(n! * n)
def p1(data):
    people, happy = parse(data)
    return best(people, happy)

# space: O(n!)
# time:  O(n! * n)
def p2(data):
    people, happy = parse(data)
    for p in people:
        happy[('me', p)] = 0
        happy[(p, 'me')] = 0
    people.add('me')
    return best(people, happy)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
