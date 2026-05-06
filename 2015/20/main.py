# https://adventofcode.com/2015/day/20

# space: O(N)
# time:  O(N log N)
def p1(data):
    target = int(data)
    N = target // 10
    houses = [0] * (N + 1)
    for elf in range(1, N + 1):
        for h in range(elf, N + 1, elf):
            houses[h] += elf * 10
    for i, v in enumerate(houses):
        if v >= target:
            return i

# space: O(N)
# time:  O(N log N)
def p2(data):
    target = int(data)
    N = target // 10
    houses = [0] * (N + 1)
    for elf in range(1, N + 1):
        for h in range(elf, min(N + 1, elf * 50 + 1), elf):
            houses[h] += elf * 11
    for i, v in enumerate(houses):
        if v >= target:
            return i

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
