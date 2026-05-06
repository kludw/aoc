# https://adventofcode.com/2018/day/9

import re
from collections import deque

def play(players, last):
    circle = deque([0])
    scores = [0] * players
    for marble in range(1, last + 1):
        if marble % 23 == 0:
            circle.rotate(7)
            scores[marble % players] += marble + circle.pop()
            circle.rotate(-1)
        else:
            circle.rotate(-1)
            circle.append(marble)
    return max(scores)

# space: O(last)
# time:  O(last)
def p1(data):
    p, last = map(int, re.findall(r'\d+', data))
    return play(p, last)

# space: O(last*100)
# time:  O(last*100)
def p2(data):
    p, last = map(int, re.findall(r'\d+', data))
    return play(p, last * 100)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
