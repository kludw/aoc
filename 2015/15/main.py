# https://adventofcode.com/2015/day/15

from math import prod

TOTAL = 100

def parse(data):
    ingredients = []
    for line in data.splitlines():
        nums = [int(x.rstrip(',')) for x in line.split() if x.lstrip('-').rstrip(',').isdigit()]
        ingredients.append(nums)  # [cap, dur, fla, tex, cal]
    return ingredients

def distributions(n, total):
    if n == 1:
        yield (total,)
        return
    for i in range(total + 1):
        for rest in distributions(n - 1, total - i):
            yield (i,) + rest

def score(amounts, ingredients, only_500_cal=False):
    totals = [sum(a * ing[i] for a, ing in zip(amounts, ingredients)) for i in range(5)]
    if only_500_cal and totals[4] != 500:
        return 0
    return prod(max(0, t) for t in totals[:4])

# space: O(1)
# time:  O(C(n+99,99))
def p1(data):
    ing = parse(data)
    return max(score(a, ing) for a in distributions(len(ing), TOTAL))

# space: O(1)
# time:  O(C(n+99,99))
def p2(data):
    ing = parse(data)
    return max(score(a, ing, only_500_cal=True) for a in distributions(len(ing), TOTAL))

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
