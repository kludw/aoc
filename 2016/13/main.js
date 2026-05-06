// https://adventofcode.com/2016/day/13
import { readFileSync } from 'fs';

function isOpen(x, y, fav) {
  if (x < 0 || y < 0) return false;
  const n = x*x + 3*x + 2*x*y + y + y*y + fav;
  let bits = 0;
  for (let v = n; v; v >>>= 1) bits += v & 1;
  return bits % 2 === 0;
}

const NEIGHBORS = [[1,0],[-1,0],[0,1],[0,-1]];

// space: O(s)
// time:  O(s)
function p1(data) {
  const fav = +data;
  const target = '31,39';
  let frontier = [[1, 1]];
  const seen = new Set(['1,1']);
  for (let steps = 0; ; steps++) {
    const next = [];
    for (const [x, y] of frontier) {
      if (`${x},${y}` === target) return steps;
      for (const [dx, dy] of NEIGHBORS) {
        const nx = x + dx, ny = y + dy, k = `${nx},${ny}`;
        if (!seen.has(k) && isOpen(nx, ny, fav)) {
          seen.add(k);
          next.push([nx, ny]);
        }
      }
    }
    frontier = next;
  }
}

// space: O(s)
// time:  O(s)
function p2(data) {
  const fav = +data;
  let frontier = [[1, 1]];
  const seen = new Set(['1,1']);
  for (let steps = 0; steps < 50; steps++) {
    const next = [];
    for (const [x, y] of frontier) {
      for (const [dx, dy] of NEIGHBORS) {
        const nx = x + dx, ny = y + dy, k = `${nx},${ny}`;
        if (!seen.has(k) && isOpen(nx, ny, fav)) {
          seen.add(k);
          next.push([nx, ny]);
        }
      }
    }
    frontier = next;
  }
  return seen.size;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
