// https://adventofcode.com/2016/day/24
import { readFileSync } from 'fs';

function setup(data) {
  const grid = data.split('\n');
  const points = {};
  for (let y = 0; y < grid.length; y++) {
    for (let x = 0; x < grid[y].length; x++) {
      const c = grid[y][x];
      if (c >= '0' && c <= '9') points[c] = [x, y];
    }
  }
  return { grid, points };
}

function bfsDistances(grid, sx, sy) {
  const dist = {};
  let queue = [[sx, sy, 0]];
  const seen = new Set([`${sx},${sy}`]);
  while (queue.length) {
    const next = [];
    for (const [x, y, s] of queue) {
      const c = grid[y][x];
      if (c >= '0' && c <= '9') dist[c] = s;
      for (const [dx, dy] of [[1,0],[-1,0],[0,1],[0,-1]]) {
        const nx = x + dx, ny = y + dy, k = `${nx},${ny}`;
        if (seen.has(k) || grid[ny]?.[nx] === '#' || grid[ny]?.[nx] === undefined) continue;
        seen.add(k);
        next.push([nx, ny, s + 1]);
      }
    }
    queue = next;
  }
  return dist;
}

function buildDistMatrix(data) {
  const { grid, points } = setup(data);
  const labels = Object.keys(points).sort();
  const dist = {};
  for (const l of labels) {
    dist[l] = bfsDistances(grid, ...points[l]);
  }
  return { labels, dist };
}

function permutations(arr) {
  if (arr.length <= 1) return [arr];
  const result = [];
  for (let i = 0; i < arr.length; i++) {
    const rest = [...arr.slice(0, i), ...arr.slice(i + 1)];
    for (const p of permutations(rest)) result.push([arr[i], ...p]);
  }
  return result;
}

// space: O(n!)
// time:  O(n! * n)
function p1(data) {
  const { labels, dist } = buildDistMatrix(data);
  const others = labels.filter(l => l !== '0');
  let best = Infinity;
  for (const perm of permutations(others)) {
    let total = 0;
    let cur = '0';
    for (const next of perm) {
      total += dist[cur][next];
      cur = next;
    }
    if (total < best) best = total;
  }
  return best;
}

// space: O(n!)
// time:  O(n! * n)
function p2(data) {
  const { labels, dist } = buildDistMatrix(data);
  const others = labels.filter(l => l !== '0');
  let best = Infinity;
  for (const perm of permutations(others)) {
    let total = 0;
    let cur = '0';
    for (const next of perm) {
      total += dist[cur][next];
      cur = next;
    }
    total += dist[cur]['0'];
    if (total < best) best = total;
  }
  return best;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
