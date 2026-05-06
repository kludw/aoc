# https://adventofcode.com/2018/day/19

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

def run(ip_reg, program, reg, ip_limit=None):
    ip = 0
    steps = 0
    while 0 <= ip < len(program):
        if ip_limit and steps > ip_limit:
            return reg
        reg[ip_reg] = ip
        op, a, b, c = program[ip]
        reg[c] = OPS[op](reg, a, b)
        ip = reg[ip_reg] + 1
        steps += 1
    return reg

# Sum of divisors
def divisor_sum(n):
    total = 0
    for i in range(1, int(n ** 0.5) + 1):
        if n % i == 0:
            total += i
            if i != n // i:
                total += n // i
    return total

# space: O(n)
# time:  O(steps)
def p1(data):
    ip_reg, program = parse(data)
    reg = [0] * 6
    run(ip_reg, program, reg)
    return reg[0]

# Decoded: program computes sum of divisors of a large number stored in a register
# space: O(1)
# time:  O(sqrt(N))
def p2(data):
    ip_reg, program = parse(data)
    # Run a few hundred steps with reg[0]=1 to determine the target N
    reg = [1, 0, 0, 0, 0, 0]
    run(ip_reg, program, reg, ip_limit=500)
    N = max(reg)
    return divisor_sum(N)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
