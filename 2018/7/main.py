# https://adventofcode.com/2018/day/7

import re
from collections import defaultdict

def parse(data):
    deps = defaultdict(set)  # node -> set of prereqs
    nodes = set()
    for line in data.splitlines():
        m = re.match(r'Step (\w) must be finished before step (\w) can begin\.', line)
        a, b = m.group(1), m.group(2)
        deps[b].add(a)
        nodes.add(a)
        nodes.add(b)
    return deps, nodes

# space: O(n)
# time:  O(n^2)
def p1(data):
    deps, nodes = parse(data)
    done = []
    remaining = set(nodes)
    while remaining:
        ready = sorted(n for n in remaining if not deps[n])
        n = ready[0]
        done.append(n)
        remaining.remove(n)
        for v in deps.values():
            v.discard(n)
    return ''.join(done)

# space: O(n)
# time:  O(n * t)
def p2(data):
    deps, nodes = parse(data)
    workers = [None] * 5  # (task, finish_time)
    t = 0
    done = set()
    while len(done) < len(nodes):
        # Free workers whose tasks finished
        for i, w in enumerate(workers):
            if w and w[1] <= t:
                done.add(w[0])
                for v in deps.values():
                    v.discard(w[0])
                workers[i] = None
        ready = sorted(n for n in nodes if n not in done and not deps[n] and n not in {w[0] for w in workers if w})
        for i, w in enumerate(workers):
            if w is None and ready:
                task = ready.pop(0)
                workers[i] = (task, t + 60 + ord(task) - ord('A') + 1)
        t += 1
    return t - 1

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
