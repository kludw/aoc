# https://adventofcode.com/2018/day/14

# space: O(n)
# time:  O(n)
def p1(data):
    n = int(data)
    recipes = bytearray([3, 7])
    a, b = 0, 1
    while len(recipes) < n + 10:
        s = recipes[a] + recipes[b]
        if s >= 10:
            recipes.append(s // 10)
        recipes.append(s % 10)
        a = (a + 1 + recipes[a]) % len(recipes)
        b = (b + 1 + recipes[b]) % len(recipes)
    return ''.join(str(d) for d in recipes[n:n+10])

# space: O(n)
# time:  O(n)
def p2(data):
    target = bytearray(int(c) for c in data)
    L = len(target)
    recipes = bytearray([3, 7])
    a, b = 0, 1
    while True:
        s = recipes[a] + recipes[b]
        if s >= 10:
            recipes.append(s // 10)
            if len(recipes) >= L and recipes[-L:] == target:
                return len(recipes) - L
        recipes.append(s % 10)
        if len(recipes) >= L and recipes[-L:] == target:
            return len(recipes) - L
        a = (a + 1 + recipes[a]) % len(recipes)
        b = (b + 1 + recipes[b]) % len(recipes)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
