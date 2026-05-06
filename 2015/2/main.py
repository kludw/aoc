# https://adventofcode.com/2015/day/2

def parse(data):
    return [tuple(sorted(map(int, line.split('x')))) for line in data.splitlines()]

# space: O(n)
# time:  O(n)
def p1(data):
    total = 0
    for a, b, c in parse(data):
        total += 2*a*b + 2*b*c + 2*a*c + a*b
    return total

# space: O(n)
# time:  O(n)
def p2(data):
    total = 0
    for a, b, c in parse(data):
        total += 2*a + 2*b + a*b*c
    return total

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
