# https://adventofcode.com/2015/day/21

from itertools import combinations
from math import ceil

WEAPONS = [(8,4,0),(10,5,0),(25,6,0),(40,7,0),(74,8,0)]
ARMOR   = [(0,0,0),(13,0,1),(31,0,2),(53,0,3),(75,0,4),(102,0,5)]
RINGS   = [(0,0,0),(0,0,0),(25,1,0),(50,2,0),(100,3,0),(20,0,1),(40,0,2),(80,0,3)]

PLAYER_HP = 100

def parse_boss(data):
    lines = data.splitlines()
    return int(lines[0].split(': ')[1]), int(lines[1].split(': ')[1]), int(lines[2].split(': ')[1])

def player_wins(p_dmg, p_arm, b_hp, b_dmg, b_arm):
    p_dpr = max(1, p_dmg - b_arm)
    b_dpr = max(1, b_dmg - p_arm)
    turns_to_kill_boss = ceil(b_hp / p_dpr)
    turns_to_kill_player = ceil(PLAYER_HP / b_dpr)
    return turns_to_kill_boss <= turns_to_kill_player

def loadouts():
    for w in WEAPONS:
        for a in ARMOR:
            for r1, r2 in combinations(range(len(RINGS)), 2):
                items = [w, a, RINGS[r1], RINGS[r2]]
                cost = sum(i[0] for i in items)
                dmg = sum(i[1] for i in items)
                arm = sum(i[2] for i in items)
                yield cost, dmg, arm

# space: O(1)
# time:  O(loadouts) = ~5*6*28 = 840
def p1(data):
    boss = parse_boss(data)
    return min(c for c, d, a in loadouts() if player_wins(d, a, *boss))

# space: O(1)
# time:  O(loadouts)
def p2(data):
    boss = parse_boss(data)
    return max(c for c, d, a in loadouts() if not player_wins(d, a, *boss))

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
