# https://adventofcode.com/2018/day/4

import re
from collections import defaultdict

def schedules(data):
    # returns { guard_id: [count per minute 0..59] }
    sleeps = defaultdict(lambda: [0] * 60)
    guard = None
    sleep_start = None
    for line in sorted(data.splitlines()):
        m = re.match(r'\[\d+-\d+-\d+ \d+:(\d+)\] (.*)', line)
        minute, action = int(m.group(1)), m.group(2)
        if 'Guard' in action:
            guard = int(re.search(r'#(\d+)', action).group(1))
        elif 'asleep' in action:
            sleep_start = minute
        elif 'wakes' in action:
            for i in range(sleep_start, minute):
                sleeps[guard][i] += 1
    return sleeps

# space: O(g)
# time:  O(n)
def p1(data):
    sleeps = schedules(data)
    sleepiest = max(sleeps, key=lambda g: sum(sleeps[g]))
    minute = max(range(60), key=lambda m: sleeps[sleepiest][m])
    return sleepiest * minute

# space: O(g)
# time:  O(n)
def p2(data):
    sleeps = schedules(data)
    best_guard, best_minute, best_count = 0, 0, 0
    for g, mins in sleeps.items():
        for i, c in enumerate(mins):
            if c > best_count:
                best_count, best_guard, best_minute = c, g, i
    return best_guard * best_minute

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
