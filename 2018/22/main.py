# https://adventofcode.com/2018/day/22

import re
import heapq

def parse(data):
    nums = list(map(int, re.findall(r'\d+', data)))
    return nums[0], (nums[1], nums[2])

def build_erosion(depth, target, w, h):
    erosion = {}
    for y in range(h):
        for x in range(w):
            if (x, y) == target or (x == 0 and y == 0):
                gi = 0
            elif y == 0:
                gi = x * 16807
            elif x == 0:
                gi = y * 48271
            else:
                gi = erosion[(x-1, y)] * erosion[(x, y-1)]
            erosion[(x, y)] = (gi + depth) % 20183
    return erosion

# space: O(area)
# time:  O(area)
def p1(data):
    depth, target = parse(data)
    e = build_erosion(depth, target, target[0] + 1, target[1] + 1)
    return sum(v % 3 for v in e.values())

# Tools: 0=climbing gear, 1=torch, 2=neither
# Region types: 0=rocky (allows climbing or torch), 1=wet (climbing or neither), 2=narrow (torch or neither)
ALLOWED = {0: {0, 1}, 1: {0, 2}, 2: {1, 2}}

# space: O(area)
# time:  O(area * log)
def p2(data):
    depth, target = parse(data)
    # Build large enough erosion grid (target + buffer)
    W = target[0] + 60
    H = target[1] + 60
    e = build_erosion(depth, target, W, H)
    region = {pos: v % 3 for pos, v in e.items()}
    # Dijkstra: state = (x, y, tool)
    # Start: (0, 0, torch=1). Goal: (target, torch=1).
    pq = [(0, 0, 0, 1)]
    dist = {(0, 0, 1): 0}
    while pq:
        d, x, y, t = heapq.heappop(pq)
        if (x, y) == target and t == 1:
            return d
        if d > dist.get((x, y, t), float('inf')):
            continue
        # Switch tool (7 minutes)
        for nt in ALLOWED[region[(x, y)]]:
            if nt == t: continue
            nd = d + 7
            if nd < dist.get((x, y, nt), float('inf')):
                dist[(x, y, nt)] = nd
                heapq.heappush(pq, (nd, x, y, nt))
        # Move (1 minute)
        for dx, dy in [(1, 0), (-1, 0), (0, 1), (0, -1)]:
            nx, ny = x + dx, y + dy
            if nx < 0 or ny < 0 or nx >= W or ny >= H: continue
            if t not in ALLOWED[region[(nx, ny)]]: continue
            nd = d + 1
            if nd < dist.get((nx, ny, t), float('inf')):
                dist[(nx, ny, t)] = nd
                heapq.heappush(pq, (nd, nx, ny, t))

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
