# https://adventofcode.com/2015/day/4

from hashlib import md5

def mine(key, prefix):
    n = 1
    while True:
        if md5(f'{key}{n}'.encode()).hexdigest().startswith(prefix):
            return n
        n += 1

# space: O(1)
# time:  O(k) where k is the answer
def p1(data):
    return mine(data, '00000')

# space: O(1)
# time:  O(k) where k is the answer
def p2(data):
    return mine(data, '000000')

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
