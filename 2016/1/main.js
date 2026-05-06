// https://adventofcode.com/2016/day/1
import { readFileSync } from 'fs';

// dx, dy for facing 0=N, 1=E, 2=S, 3=W
const DX = [0, 1, 0, -1];
const DY = [1, 0, -1, 0];

function parse(data) {
  return data.split(', ').map(s => [s[0], +s.slice(1)]);
}

// space: O(1)
// time:  O(n)
function p1(data) {
  let dir = 0, x = 0, y = 0;
  for (const [turn, n] of parse(data)) {
    dir = (dir + (turn === 'R' ? 1 : 3)) % 4;
    x += DX[dir] * n;
    y += DY[dir] * n;
  }
  return Math.abs(x) + Math.abs(y);
}

// space: O(n)
// time:  O(n)
function p2(data) {
  let dir = 0, x = 0, y = 0;
  const seen = new Set([`0,0`]);
  for (const [turn, n] of parse(data)) {
    dir = (dir + (turn === 'R' ? 1 : 3)) % 4;
    for (let i = 0; i < n; i++) {
      x += DX[dir];
      y += DY[dir];
      const key = `${x},${y}`;
      if (seen.has(key)) return Math.abs(x) + Math.abs(y);
      seen.add(key);
    }
  }
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
