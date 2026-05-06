# https://adventofcode.com/2015/day/12

import json
import re

def total(obj, skip_red=False):
    if isinstance(obj, dict):
        if skip_red and 'red' in obj.values():
            return 0
        return sum(total(v, skip_red) for v in obj.values())
    if isinstance(obj, list):
        return sum(total(v, skip_red) for v in obj)
    if isinstance(obj, int):
        return obj
    return 0

# space: O(n)
# time:  O(n)
def p1(data):
    return sum(int(x) for x in re.findall(r'-?\d+', data))

# space: O(n)
# time:  O(n)
def p2(data):
    return total(json.loads(data), skip_red=True)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
