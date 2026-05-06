# https://adventofcode.com/2018/day/24

import re

class Group:
    def __init__(self, side, units, hp, weak, immune, atk, atype, init):
        self.side = side
        self.units = units
        self.hp = hp
        self.weak = weak
        self.immune = immune
        self.atk = atk
        self.atype = atype
        self.init = init
    @property
    def power(self): return self.units * self.atk
    def damage_to(self, target):
        if self.atype in target.immune: return 0
        d = self.power
        if self.atype in target.weak: d *= 2
        return d

def parse(data, boost=0):
    groups = []
    side = None
    for line in data.splitlines():
        if line.startswith('Immune'): side = 'immune'; continue
        if line.startswith('Infection'): side = 'infection'; continue
        if not line.strip(): continue
        m = re.match(r'(\d+) units each with (\d+) hit points (?:\(([^)]+)\) )?with an attack that does (\d+) (\w+) damage at initiative (\d+)', line)
        units, hp, paren, atk, atype, init = m.groups()
        weak, immune = set(), set()
        if paren:
            for part in paren.split('; '):
                if part.startswith('weak to '):
                    weak = set(part[8:].split(', '))
                elif part.startswith('immune to '):
                    immune = set(part[10:].split(', '))
        atk = int(atk)
        if side == 'immune': atk += boost
        groups.append(Group(side, int(units), int(hp), weak, immune, atk, atype, int(init)))
    return groups

def battle(groups):
    while True:
        sides = {g.side for g in groups if g.units > 0}
        if len(sides) < 2:
            break
        # Target selection
        groups.sort(key=lambda g: (-g.power, -g.init))
        targets = {}
        targeted = set()
        for g in groups:
            if g.units <= 0: continue
            best = None
            for t in groups:
                if t.side == g.side or t.units <= 0 or id(t) in targeted: continue
                d = g.damage_to(t)
                if d == 0: continue
                key = (d, t.power, t.init)
                if best is None or key > best[0]:
                    best = (key, t)
            if best:
                targets[id(g)] = best[1]
                targeted.add(id(best[1]))
        # Attack in initiative order
        any_killed = False
        for g in sorted(groups, key=lambda g: -g.init):
            if g.units <= 0: continue
            if id(g) not in targets: continue
            t = targets[id(g)]
            d = g.damage_to(t)
            killed = min(t.units, d // t.hp)
            if killed > 0: any_killed = True
            t.units -= killed
        if not any_killed:
            return None  # stalemate
    survivors = [g for g in groups if g.units > 0]
    if not survivors: return None
    return survivors[0].side, sum(g.units for g in survivors)

# space: O(n)
# time:  O(n^2 * rounds)
def p1(data):
    groups = parse(data)
    result = battle(groups)
    return result[1]

# space: O(n)
# time:  O(n^2 * rounds * boosts)
def p2(data):
    boost = 1
    while True:
        groups = parse(data, boost)
        result = battle(groups)
        if result and result[0] == 'immune':
            return result[1]
        boost += 1

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
