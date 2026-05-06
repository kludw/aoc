# https://adventofcode.com/2015/day/8

# space: O(n)
# time:  O(n)
def p1(data):
    total = 0
    for line in data.splitlines():
        decoded = eval(line)  # safe: input is just string literals
        total += len(line) - len(decoded)
    return total

# space: O(n)
# time:  O(n)
def p2(data):
    total = 0
    for line in data.splitlines():
        encoded = '"' + line.replace('\\', '\\\\').replace('"', '\\"') + '"'
        total += len(encoded) - len(line)
    return total

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
