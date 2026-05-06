# https://adventofcode.com/2018/day/12

def parse(data):
    blocks = data.split('\n\n')
    state = blocks[0].split(': ')[1]
    rules = {}
    for line in blocks[1].splitlines():
        pattern, result = line.split(' => ')
        rules[pattern] = result
    return state, rules

def step(state, offset, rules):
    # Pad with 4 dots; new[k] corresponds to padded position k+2 (= original offset - 2 + k)
    padded = '....' + state + '....'
    new = ''
    for i in range(2, len(padded) - 2):
        new += rules.get(padded[i-2:i+3], '.')
    # new[0] is at absolute position offset - 2; after stripping `left` dots, new state starts at offset - 2 + left
    left = len(new) - len(new.lstrip('.'))
    return new.strip('.'), offset - 2 + left

def score(state, offset):
    return sum(i + offset for i, c in enumerate(state) if c == '#')

# space: O(n)
# time:  O(n * gens)
def p1(data):
    state, rules = parse(data)
    offset = 0
    for _ in range(20):
        state, offset = step(state, offset, rules)
    return score(state, offset)

# space: O(n)
# time:  O(n * cycle_detection_gens)
def p2(data):
    state, rules = parse(data)
    offset = 0
    prev_score = 0
    prev_diff = 0
    same_diff_count = 0
    for gen in range(1, 1000):
        state, offset = step(state, offset, rules)
        s = score(state, offset)
        diff = s - prev_score
        if diff == prev_diff:
            same_diff_count += 1
            if same_diff_count > 10:
                # stable - extrapolate
                remaining = 50_000_000_000 - gen
                return s + remaining * diff
        else:
            same_diff_count = 0
        prev_diff = diff
        prev_score = s

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
