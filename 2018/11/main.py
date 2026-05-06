# https://adventofcode.com/2018/day/11

N = 300

def power_level(x, y, serial):
    rid = x + 10
    p = rid * y + serial
    p *= rid
    return (p // 100) % 10 - 5

def summed_area(serial):
    # sat[y][x] = sum of power[1..x, 1..y]
    sat = [[0] * (N + 1) for _ in range(N + 1)]
    for y in range(1, N + 1):
        for x in range(1, N + 1):
            sat[y][x] = power_level(x, y, serial) + sat[y-1][x] + sat[y][x-1] - sat[y-1][x-1]
    return sat

def square_sum(sat, x, y, s):
    # sum of square with top-left (x,y) and size s
    return sat[y+s-1][x+s-1] - sat[y-1][x+s-1] - sat[y+s-1][x-1] + sat[y-1][x-1]

# space: O(N^2)
# time:  O(N^2)
def p1(data):
    sat = summed_area(int(data))
    best, best_xy = -float('inf'), None
    for y in range(1, N - 2):
        for x in range(1, N - 2):
            s = square_sum(sat, x, y, 3)
            if s > best:
                best, best_xy = s, (x, y)
    return f'{best_xy[0]},{best_xy[1]}'

# space: O(N^2)
# time:  O(N^3)
def p2(data):
    sat = summed_area(int(data))
    best, best_xys = -float('inf'), None
    for size in range(1, N + 1):
        for y in range(1, N - size + 2):
            for x in range(1, N - size + 2):
                s = square_sum(sat, x, y, size)
                if s > best:
                    best, best_xys = s, (x, y, size)
    return f'{best_xys[0]},{best_xys[1]},{best_xys[2]}'

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
