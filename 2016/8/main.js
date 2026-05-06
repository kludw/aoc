// https://adventofcode.com/2016/day/8
import { readFileSync } from 'fs';

const W = 50, H = 6;

function run(data) {
  const grid = Array.from({ length: H }, () => Array(W).fill(false));
  for (const line of data.split('\n')) {
    let m;
    if (m = line.match(/^rect (\d+)x(\d+)$/)) {
      const [a, b] = [+m[1], +m[2]];
      for (let r = 0; r < b; r++) for (let c = 0; c < a; c++) grid[r][c] = true;
    } else if (m = line.match(/^rotate row y=(\d+) by (\d+)$/)) {
      const [y, by] = [+m[1], +m[2]];
      const row = grid[y].slice();
      for (let c = 0; c < W; c++) grid[y][(c + by) % W] = row[c];
    } else if (m = line.match(/^rotate column x=(\d+) by (\d+)$/)) {
      const [x, by] = [+m[1], +m[2]];
      const col = grid.map(row => row[x]);
      for (let r = 0; r < H; r++) grid[(r + by) % H][x] = col[r];
    }
  }
  return grid;
}

// space: O(W*H)
// time:  O(n * W*H)
function p1(data) {
  return run(data).flat().filter(Boolean).length;
}

// space: O(W*H)
// time:  O(n * W*H)
function p2(data) {
  return '\n' + run(data).map(r => r.map(p => p ? '#' : ' ').join('')).join('\n');
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
