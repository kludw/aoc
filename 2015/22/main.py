# https://adventofcode.com/2015/day/22

SPELLS = [
    ('missile', 53),
    ('drain',   73),
    ('shield', 113),
    ('poison', 173),
    ('recharge', 229),
]

def parse_boss(data):
    lines = data.splitlines()
    return int(lines[0].split(': ')[1]), int(lines[1].split(': ')[1])

def search(b_hp, b_dmg, hard_mode):
    best = [float('inf')]

    def apply_effects(p_hp, p_mana, b_hp, shield, poison, recharge):
        armor = 7 if shield > 0 else 0
        if poison > 0:
            b_hp -= 3
        if recharge > 0:
            p_mana += 101
        return p_hp, p_mana, b_hp, max(0, shield-1), max(0, poison-1), max(0, recharge-1), armor

    def dfs(p_hp, p_mana, b_hp, shield, poison, recharge, spent, player_turn):
        if spent >= best[0]:
            return
        if player_turn and hard_mode:
            p_hp -= 1
            if p_hp <= 0:
                return
        p_hp, p_mana, b_hp, shield, poison, recharge, armor = apply_effects(p_hp, p_mana, b_hp, shield, poison, recharge)
        if b_hp <= 0:
            best[0] = min(best[0], spent)
            return
        if not player_turn:
            dmg = max(1, b_dmg - armor)
            p_hp -= dmg
            if p_hp <= 0:
                return
            dfs(p_hp, p_mana, b_hp, shield, poison, recharge, spent, True)
            return
        for name, cost in SPELLS:
            if cost > p_mana:
                continue
            if name == 'shield' and shield > 0: continue
            if name == 'poison' and poison > 0: continue
            if name == 'recharge' and recharge > 0: continue
            np_hp, np_mana, nb_hp = p_hp, p_mana - cost, b_hp
            ns, npois, nr = shield, poison, recharge
            if name == 'missile':
                nb_hp -= 4
            elif name == 'drain':
                nb_hp -= 2
                np_hp += 2
            elif name == 'shield':
                ns = 6
            elif name == 'poison':
                npois = 6
            elif name == 'recharge':
                nr = 5
            if nb_hp <= 0:
                best[0] = min(best[0], spent + cost)
                continue
            dfs(np_hp, np_mana, nb_hp, ns, npois, nr, spent + cost, False)

    dfs(50, 500, b_hp, 0, 0, 0, 0, True)
    return best[0]

# space: O(d) d = recursion depth
# time:  O(5^d) pruned by best-so-far
def p1(data):
    return search(*parse_boss(data), hard_mode=False)

# space: O(d)
# time:  O(5^d)
def p2(data):
    return search(*parse_boss(data), hard_mode=True)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
