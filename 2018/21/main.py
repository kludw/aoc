# https://adventofcode.com/2018/day/21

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
    lines = data.split('\n')
    ip_reg = int(lines[0].split()[1])
    program = []
    for line in lines[1:]:
        parts = line.split()
        program.append((parts[0], int(parts[1]), int(parts[2]), int(parts[3])))
    return ip_reg, program

def values_at_check(data):
    """Yield values of register at the eqrr ?,0 check; decoded inner loop for speed."""
    # Extract the magic constant from line 7 (seti X 0 2)
    lines = data.split('\n')[1:]
    magic = int(lines[7].split()[1])
    r2 = 0
    while True:
        r5 = r2 | 65536
        r2 = magic
        while True:
            r2 = ((r2 + (r5 & 255)) & 0xFFFFFF) * 65899 & 0xFFFFFF
            if r5 < 256: break
            r5 //= 256
        yield r2

# space: O(1)
# time:  O(steps to first check)
def p1(data):
    return next(values_at_check(data))

# space: O(values)
# time:  O(steps to cycle)
def p2(data):
    seen = set()
    last = None
    for v in values_at_check(data):
        if v in seen:
            return last
        seen.add(v)
        last = v

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
