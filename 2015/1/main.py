# https://adventofcode.com/2015/day/1

# space: O(1)
# time:  O(n)
def p1(data):
    up = data.count('(')
    down = data.count(')')
    return up - down

# space: O(1)
# time:  O(n)
def p2(data):
    floor = 0
    for i, c in enumerate(data, 1):
        if c == '(':
            floor += 1
        else:
            floor -= 1
        if floor < 0:
            return i

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()
    
    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')