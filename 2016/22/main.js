// https://adventofcode.com/2016/day/22
import { readFileSync } from 'fs';

function parse(data) {
  const nodes = [];
  for (const line of data.split('\n').slice(2)) {
    const m = line.match(/x(\d+)-y(\d+)\s+(\d+)T\s+(\d+)T\s+(\d+)T/);
    nodes.push({ x: +m[1], y: +m[2], size: +m[3], used: +m[4], avail: +m[5] });
  }
  return nodes;
}

// space: O(n)
// time:  O(n^2)
function p1(data) {
  const nodes = parse(data);
  let count = 0;
  for (const a of nodes) {
    if (a.used === 0) continue;
    for (const b of nodes) {
      if (a === b) continue;
      if (a.used <= b.avail) count++;
    }
  }
  return count;
}

// space: O(W*H)
// time:  O(W*H * search)
function p2(data) {
  // For real inputs the grid layout is: one empty node, large "wall" nodes (used > 100), and ordinary nodes.
  // Steps = (manhattan from empty -> just-left-of-goal avoiding walls) + 5 * (goalX - 1)
  const nodes = parse(data);
  const W = Math.max(...nodes.map(n => n.x)) + 1;
  const H = Math.max(...nodes.map(n => n.y)) + 1;
  const grid = Array.from({ length: H }, () => Array(W).fill(null));
  for (const n of nodes) grid[n.y][n.x] = n;
  let empty;
  for (const n of nodes) if (n.used === 0) empty = n;
  const goalX = W - 1, goalY = 0;
  const targetX = goalX - 1, targetY = goalY;
  // BFS empty to (targetX, targetY) avoiding walls (used > 100, conservatively > empty.size)
  const seen = Array.from({ length: H }, () => Array(W).fill(false));
  let queue = [[empty.x, empty.y, 0]];
  seen[empty.y][empty.x] = true;
  let bfsSteps = -1;
  while (queue.length) {
    const next = [];
    for (const [x, y, s] of queue) {
      if (x === targetX && y === targetY) { bfsSteps = s; queue = []; break; }
      for (const [dx, dy] of [[1,0],[-1,0],[0,1],[0,-1]]) {
        const nx = x + dx, ny = y + dy;
        if (nx < 0 || nx >= W || ny < 0 || ny >= H || seen[ny][nx]) continue;
        if (grid[ny][nx].used > 100) continue;  // wall
        seen[ny][nx] = true;
        next.push([nx, ny, s + 1]);
      }
    }
    if (bfsSteps >= 0) break;
    queue = next;
  }
  return bfsSteps + 1 + 5 * (goalX - 1);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
