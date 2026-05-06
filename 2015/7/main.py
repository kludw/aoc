# https://adventofcode.com/2015/day/7
import sys
sys.setrecursionlimit(10000)

def parse(data):
    rules = {}
    for line in data.splitlines():
        expr, wire = line.split(' -> ')
        rules[wire] = expr.split()
    return rules

def evaluate(rules, wire, cache):
    if wire.isdigit():
        return int(wire)
    if wire in cache:
        return cache[wire]
    expr = rules[wire]
    if len(expr) == 1:
        val = evaluate(rules, expr[0], cache)
    elif len(expr) == 2:  # NOT x
        val = ~evaluate(rules, expr[1], cache) & 0xFFFF
    else:
        a, op, b = expr
        a, b = evaluate(rules, a, cache), evaluate(rules, b, cache)
        if op == 'AND':    val = a & b
        elif op == 'OR':   val = a | b
        elif op == 'LSHIFT': val = (a << b) & 0xFFFF
        elif op == 'RSHIFT': val = a >> b
    cache[wire] = val
    return val

# space: O(n)
# time:  O(n)
def p1(data):
    return evaluate(parse(data), 'a', {})

# space: O(n)
# time:  O(n)
def p2(data):
    rules = parse(data)
    a1 = evaluate(rules, 'a', {})
    rules['b'] = [str(a1)]
    return evaluate(rules, 'a', {})

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
