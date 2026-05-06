# https://adventofcode.com/2018/day/15

from collections import deque

# Reading order: (y, x) - up before down, left before right
DIRS = [(-1, 0), (0, -1), (0, 1), (1, 0)]  # already in reading order for tie-breaking

class Unit:
    def __init__(self, kind, y, x, attack):
        self.kind = kind
        self.y = y
        self.x = x
        self.hp = 200
        self.attack = attack
        self.alive = True
    def __repr__(self):
        return f'{self.kind}({self.y},{self.x},hp={self.hp})'

def parse(data, elf_attack=3):
    grid = []
    units = []
    for y, line in enumerate(data.split('\n')):
        row = []
        for x, ch in enumerate(line):
            if ch in 'EG':
                attack = elf_attack if ch == 'E' else 3
                units.append(Unit(ch, y, x, attack))
                row.append('.')
            else:
                row.append(ch)
        grid.append(row)
    return grid, units

def bfs_distances(grid, units, sy, sx):
    """BFS from (sy, sx) returning dict of {(y, x): distance}."""
    occupied = {(u.y, u.x) for u in units if u.alive}
    occupied.discard((sy, sx))
    dist = {(sy, sx): 0}
    q = deque([(sy, sx)])
    while q:
        y, x = q.popleft()
        for dy, dx in DIRS:
            ny, nx = y + dy, x + dx
            if (ny, nx) in dist: continue
            if grid[ny][nx] != '.': continue
            if (ny, nx) in occupied: continue
            dist[(ny, nx)] = dist[(y, x)] + 1
            q.append((ny, nx))
    return dist

def simulate(grid, units, stop_on_elf_death=False):
    rounds = 0
    while True:
        units.sort(key=lambda u: (u.y, u.x))
        for unit in units:
            if not unit.alive:
                continue
            enemies = [u for u in units if u.alive and u.kind != unit.kind]
            if not enemies:
                # combat over
                hp_sum = sum(u.hp for u in units if u.alive)
                return rounds * hp_sum

            # In range?
            in_range = [u for u in enemies if abs(u.y - unit.y) + abs(u.x - unit.x) == 1]
            if not in_range:
                # Move
                target_squares = set()
                for e in enemies:
                    for dy, dx in DIRS:
                        ny, nx = e.y + dy, e.x + dx
                        if grid[ny][nx] == '.' and not any(u.alive and u.y == ny and u.x == nx for u in units):
                            target_squares.add((ny, nx))
                if not target_squares:
                    continue
                dists = bfs_distances(grid, units, unit.y, unit.x)
                reachable = [(d, sq) for sq in target_squares if (d := dists.get(sq)) is not None]
                if not reachable:
                    continue
                min_d = min(d for d, _ in reachable)
                chosen = min((sq for d, sq in reachable if d == min_d), key=lambda s: (s[0], s[1]))
                # Find first step toward chosen: BFS from chosen, pick neighbor of unit with min dist (and reading order)
                back_dists = bfs_distances(grid, units, chosen[0], chosen[1])
                best_step = None
                for dy, dx in DIRS:
                    ny, nx = unit.y + dy, unit.x + dx
                    if (ny, nx) in back_dists:
                        d = back_dists[(ny, nx)]
                        if best_step is None or d < best_step[0]:
                            best_step = (d, ny, nx)
                if best_step is None:
                    continue
                unit.y, unit.x = best_step[1], best_step[2]
                # Re-check in_range after moving
                in_range = [u for u in enemies if abs(u.y - unit.y) + abs(u.x - unit.x) == 1]
            if in_range:
                target = min(in_range, key=lambda u: (u.hp, u.y, u.x))
                target.hp -= unit.attack
                if target.hp <= 0:
                    target.alive = False
                    if stop_on_elf_death and target.kind == 'E':
                        return None
        units = [u for u in units if u.alive]
        rounds += 1

# space: O(grid)
# time:  O(rounds * units * grid)
def p1(data):
    grid, units = parse(data)
    return simulate(grid, units)

# space: O(grid)
# time:  O(rounds * units * grid * trials)
def p2(data):
    attack = 4
    while True:
        grid, units = parse(data, elf_attack=attack)
        result = simulate(grid, units, stop_on_elf_death=True)
        if result is not None:
            return result
        attack += 1

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
