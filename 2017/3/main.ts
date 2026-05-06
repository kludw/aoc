// https://adventofcode.com/2017/day/3
import { readFileSync } from 'fs';

// Generator: yields [x, y] for each step in the spiral, starting at 1
function* spiral(): Generator<[number, number]> {
  let x = 0, y = 0;
  yield [0, 0];
  let step = 1;
  while (true) {
    for (let i = 0; i < step; i++) { x++; yield [x, y]; }
    for (let i = 0; i < step; i++) { y--; yield [x, y]; }
    step++;
    for (let i = 0; i < step; i++) { x--; yield [x, y]; }
    for (let i = 0; i < step; i++) { y++; yield [x, y]; }
    step++;
  }
}

// space: O(1)
// time:  O(n)
function p1(data: string) {
  const target = +data;
  let i = 0;
  for (const [x, y] of spiral()) {
    i++;
    if (i === target) return Math.abs(x) + Math.abs(y);
  }
}

// space: O(n)
// time:  O(n)
function p2(data: string) {
  const target = +data;
  const grid = new Map<string, number>();
  grid.set('0,0', 1);
  let first = true;
  for (const [x, y] of spiral()) {
    if (first) { first = false; continue; }
    let sum = 0;
    for (const dx of [-1, 0, 1]) for (const dy of [-1, 0, 1]) {
      if (dx || dy) sum += grid.get(`${x+dx},${y+dy}`) || 0;
    }
    if (sum > target) return sum;
    grid.set(`${x},${y}`, sum);
  }
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
