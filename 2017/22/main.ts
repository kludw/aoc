// https://adventofcode.com/2017/day/22
import { readFileSync } from 'fs';

function setup(data: string): { grid: Map<string, string>; x: number; y: number } {
  const lines = data.split('\n');
  const grid = new Map<string, string>();
  const half = Math.floor(lines.length / 2);
  lines.forEach((line, r) => {
    [...line].forEach((c, col) => {
      if (c === '#') grid.set(`${col - half},${r - half}`, 'I');
    });
  });
  return { grid, x: 0, y: 0 };
}

// dx, dy: 0=up, 1=right, 2=down, 3=left
const DX = [0, 1, 0, -1];
const DY = [-1, 0, 1, 0];

// space: O(grid)
// time:  O(bursts)
function p1(data: string) {
  const { grid } = setup(data);
  let x = 0, y = 0, dir = 0, infections = 0;
  for (let i = 0; i < 10000; i++) {
    const k = `${x},${y}`;
    if (grid.get(k) === 'I') {
      dir = (dir + 1) % 4;
      grid.delete(k);
    } else {
      dir = (dir + 3) % 4;
      grid.set(k, 'I');
      infections++;
    }
    x += DX[dir]; y += DY[dir];
  }
  return infections;
}

// space: O(grid)
// time:  O(bursts)
function p2(data: string) {
  const { grid } = setup(data);
  let x = 0, y = 0, dir = 0, infections = 0;
  for (let i = 0; i < 10000000; i++) {
    const k = `${x},${y}`;
    const state = grid.get(k);
    if (state === 'I') {
      dir = (dir + 1) % 4;
      grid.set(k, 'F');
    } else if (state === 'F') {
      dir = (dir + 2) % 4;
      grid.delete(k);
    } else if (state === 'W') {
      grid.set(k, 'I');
      infections++;
    } else {
      // clean
      dir = (dir + 3) % 4;
      grid.set(k, 'W');
    }
    x += DX[dir]; y += DY[dir];
  }
  return infections;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
