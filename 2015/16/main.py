# https://adventofcode.com/2015/day/16

import re

TARGET = {
    'children': 3, 'cats': 7, 'samoyeds': 2, 'pomeranians': 3, 'akitas': 0,
    'vizslas': 0, 'goldfish': 5, 'trees': 3, 'cars': 2, 'perfumes': 1,
}

def parse(data):
    sues = []
    for line in data.splitlines():
        m = re.match(r'Sue (\d+): (.*)', line)
        n = int(m.group(1))
        attrs = dict((k, int(v)) for k, v in re.findall(r'(\w+): (\d+)', m.group(2)))
        sues.append((n, attrs))
    return sues

# space: O(n)
# time:  O(n)
def p1(data):
    for n, attrs in parse(data):
        if all(TARGET[k] == v for k, v in attrs.items()):
            return n

# space: O(n)
# time:  O(n)
def p2(data):
    for n, attrs in parse(data):
        ok = True
        for k, v in attrs.items():
            if k in ('cats', 'trees'):
                if v <= TARGET[k]:
                    ok = False
                    break
            elif k in ('pomeranians', 'goldfish'):
                if v >= TARGET[k]:
                    ok = False
                    break
            elif v != TARGET[k]:
                ok = False
                break
        if ok:
            return n

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
