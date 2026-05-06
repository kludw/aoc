# https://adventofcode.com/2018/day/16

import re

OPS = {
    'addr': lambda r, a, b: r[a] + r[b],
    'addi': lambda r, a, b: r[a] + b,
    'mulr': lambda r, a, b: r[a] * r[b],
    'muli': lambda r, a, b: r[a] * b,
    'banr': lambda r, a, b: r[a] & r[b],
    'bani': lambda r, a, b: r[a] & b,
    'borr': lambda r, a, b: r[a] | r[b],
    'bori': lambda r, a, b: r[a] | b,
    'setr': lambda r, a, b: r[a],
    'seti': lambda r, a, b: a,
    'gtir': lambda r, a, b: 1 if a > r[b] else 0,
    'gtri': lambda r, a, b: 1 if r[a] > b else 0,
    'gtrr': lambda r, a, b: 1 if r[a] > r[b] else 0,
    'eqir': lambda r, a, b: 1 if a == r[b] else 0,
    'eqri': lambda r, a, b: 1 if r[a] == b else 0,
    'eqrr': lambda r, a, b: 1 if r[a] == r[b] else 0,
}

def parse(data):
    parts = data.split('\n\n\n\n')
    samples_text = parts[0]
    program_text = parts[1] if len(parts) > 1 else ''
    samples = []
    for block in samples_text.split('\n\n'):
        lines = block.strip().split('\n')
        if len(lines) != 3: continue
        before = list(map(int, re.findall(r'\d+', lines[0])))
        instr = list(map(int, lines[1].split()))
        after = list(map(int, re.findall(r'\d+', lines[2])))
        samples.append((before, instr, after))
    program = [list(map(int, line.split())) for line in program_text.strip().split('\n') if line.strip()]
    return samples, program

def matches(before, instr, after):
    _, a, b, c = instr
    out = set()
    for name, fn in OPS.items():
        try:
            r = list(before)
            r[c] = fn(r, a, b)
            if r == after:
                out.add(name)
        except (IndexError, KeyError):
            pass
    return out

# space: O(n)
# time:  O(n * 16)
def p1(data):
    samples, _ = parse(data)
    return sum(1 for s in samples if len(matches(*s)) >= 3)

# space: O(n)
# time:  O(n * 16)
def p2(data):
    samples, program = parse(data)
    # Determine opcode mapping
    candidates = {i: set(OPS) for i in range(16)}
    for before, instr, after in samples:
        opcode = instr[0]
        candidates[opcode] &= matches(before, instr, after)
    # Resolve via elimination
    resolved = {}
    while candidates:
        for op, names in list(candidates.items()):
            if len(names) == 1:
                name = next(iter(names))
                resolved[op] = name
                del candidates[op]
                for other in candidates.values():
                    other.discard(name)
                break
    # Run program
    reg = [0, 0, 0, 0]
    for opcode, a, b, c in program:
        reg[c] = OPS[resolved[opcode]](reg, a, b)
    return reg[0]

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
