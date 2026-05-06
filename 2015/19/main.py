# https://adventofcode.com/2015/day/19

import re

def parse(data):
    rules_part, molecule = data.split('\n\n')
    rules = [tuple(line.split(' => ')) for line in rules_part.splitlines()]
    return rules, molecule.strip()

# space: O(n*m)
# time:  O(n*m)
def p1(data):
    rules, mol = parse(data)
    seen = set()
    for src, dst in rules:
        for m in re.finditer(src, mol):
            seen.add(mol[:m.start()] + dst + mol[m.end():])
    return len(seen)

# space: O(n)
# time:  O(n)
def p2(data):
    _, mol = parse(data)
    # Grammar trick: steps = atoms - Rn/Ar count - 2*Y count - 1
    atoms = len(re.findall(r'[A-Z][a-z]?', mol))
    rn_ar = mol.count('Rn') + mol.count('Ar')
    y = mol.count('Y')
    return atoms - rn_ar - 2 * y - 1

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
