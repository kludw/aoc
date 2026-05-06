# https://adventofcode.com/2015/day/23

def run(data, a_start=0):
    program = [line.replace(',', '').split() for line in data.splitlines()]
    regs = {'a': a_start, 'b': 0}
    pc = 0
    while 0 <= pc < len(program):
        op, *args = program[pc]
        if op == 'hlf':   regs[args[0]] //= 2; pc += 1
        elif op == 'tpl': regs[args[0]] *= 3;  pc += 1
        elif op == 'inc': regs[args[0]] += 1;  pc += 1
        elif op == 'jmp': pc += int(args[0])
        elif op == 'jie': pc += int(args[1]) if regs[args[0]] % 2 == 0 else 1
        elif op == 'jio': pc += int(args[1]) if regs[args[0]] == 1 else 1
    return regs['b']

# space: O(n)
# time:  O(steps)
def p1(data):
    return run(data, 0)

# space: O(n)
# time:  O(steps)
def p2(data):
    return run(data, 1)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
