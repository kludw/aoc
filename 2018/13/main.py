# https://adventofcode.com/2018/day/13

# Direction: 0=up, 1=right, 2=down, 3=left
DX = [0, 1, 0, -1]
DY = [-1, 0, 1, 0]
CART_DIR = {'^': 0, '>': 1, 'v': 2, '<': 3}
CART_TRACK = {'^': '|', '>': '-', 'v': '|', '<': '-'}

def parse(data):
    lines = data.split('\n')
    grid = [list(row) for row in lines]
    carts = []  # [x, y, dir, intersection_count]
    for y, row in enumerate(grid):
        for x, ch in enumerate(row):
            if ch in CART_DIR:
                carts.append([x, y, CART_DIR[ch], 0])
                grid[y][x] = CART_TRACK[ch]
    return grid, carts

def step_cart(grid, cart):
    x, y, d, n = cart
    nx, ny = x + DX[d], y + DY[d]
    track = grid[ny][nx]
    if track == '/':
        d = {0: 1, 1: 0, 2: 3, 3: 2}[d]
    elif track == '\\':
        d = {0: 3, 1: 2, 2: 1, 3: 0}[d]
    elif track == '+':
        if n % 3 == 0: d = (d - 1) % 4   # left
        elif n % 3 == 2: d = (d + 1) % 4  # right
        n += 1
    cart[0], cart[1], cart[2], cart[3] = nx, ny, d, n

# space: O(grid)
# time:  O(steps * carts)
def p1(data):
    grid, carts = parse(data)
    while True:
        carts.sort(key=lambda c: (c[1], c[0]))
        for cart in carts:
            step_cart(grid, cart)
            for other in carts:
                if other is cart: continue
                if other[0] == cart[0] and other[1] == cart[1]:
                    return f'{cart[0]},{cart[1]}'

# space: O(grid)
# time:  O(steps * carts)
def p2(data):
    grid, carts = parse(data)
    while len(carts) > 1:
        carts.sort(key=lambda c: (c[1], c[0]))
        crashed = set()
        for i, cart in enumerate(carts):
            if i in crashed: continue
            step_cart(grid, cart)
            for j, other in enumerate(carts):
                if i == j or j in crashed: continue
                if other[0] == cart[0] and other[1] == cart[1]:
                    crashed.add(i)
                    crashed.add(j)
                    break
        carts = [c for i, c in enumerate(carts) if i not in crashed]
    return f'{carts[0][0]},{carts[0][1]}'

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read()  # don't strip - track shape needs trailing whitespace
        if data.endswith('\n'):
            data = data[:-1]

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
