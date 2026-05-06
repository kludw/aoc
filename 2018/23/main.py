# https://adventofcode.com/2018/day/23

import re
import heapq

def parse(data):
    bots = []
    for line in data.splitlines():
        nums = list(map(int, re.findall(r'-?\d+', line)))
        bots.append((nums[0], nums[1], nums[2], nums[3]))
    return bots

def manhattan(a, b):
    return abs(a[0] - b[0]) + abs(a[1] - b[1]) + abs(a[2] - b[2])

# space: O(n)
# time:  O(n)
def p1(data):
    bots = parse(data)
    strongest = max(bots, key=lambda b: b[3])
    return sum(1 for b in bots if manhattan(b, strongest) <= strongest[3])

# Octree-based search: divide bounding box into cubes, prioritize by (most bots in range, smallest distance to origin, smallest size)
# space: O(boxes)
# time:  O(boxes log)
def p2(data):
    bots = parse(data)

    def in_range(box_min, size, b):
        # Distance from box (cube of side `size` from box_min) to bot b along Manhattan
        dx = max(0, max(box_min[0] - b[0], b[0] - (box_min[0] + size - 1)))
        dy = max(0, max(box_min[1] - b[1], b[1] - (box_min[1] + size - 1)))
        dz = max(0, max(box_min[2] - b[2], b[2] - (box_min[2] + size - 1)))
        return (dx + dy + dz) <= b[3]

    def count(box_min, size):
        return sum(1 for b in bots if in_range(box_min, size, b))

    # Find bounding cube around all bots, power-of-2 size
    minX = min(b[0] for b in bots); maxX = max(b[0] for b in bots)
    minY = min(b[1] for b in bots); maxY = max(b[1] for b in bots)
    minZ = min(b[2] for b in bots); maxZ = max(b[2] for b in bots)
    size = 1
    while size < max(maxX - minX, maxY - minY, maxZ - minZ) + 1:
        size *= 2

    # Priority queue: (-bot_count, dist_to_origin, size, x, y, z)
    pq = [(-len(bots), abs(minX) + abs(minY) + abs(minZ), size, minX, minY, minZ)]
    while pq:
        neg_cnt, dist, sz, x, y, z = heapq.heappop(pq)
        if sz == 1:
            return dist
        new_sz = sz // 2
        for dx in (0, new_sz):
            for dy in (0, new_sz):
                for dz in (0, new_sz):
                    nx, ny, nz = x + dx, y + dy, z + dz
                    cnt = count((nx, ny, nz), new_sz)
                    # min distance from origin to this box
                    md = (max(0, nx) if nx >= 0 else (-(nx + new_sz - 1)) if nx + new_sz - 1 < 0 else 0)
                    md += (max(0, ny) if ny >= 0 else (-(ny + new_sz - 1)) if ny + new_sz - 1 < 0 else 0)
                    md += (max(0, nz) if nz >= 0 else (-(nz + new_sz - 1)) if nz + new_sz - 1 < 0 else 0)
                    heapq.heappush(pq, (-cnt, md, new_sz, nx, ny, nz))

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
