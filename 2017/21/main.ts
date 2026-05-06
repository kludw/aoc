// https://adventofcode.com/2017/day/21
import { readFileSync } from 'fs';

type Grid = string[];

const toGrid = (s: string): Grid => s.split('/');
const toStr = (g: Grid): string => g.join('/');

function rotate(g: Grid): Grid {
  const n = g.length;
  return Array.from({ length: n }, (_, r) =>
    Array.from({ length: n }, (_, c) => g[n - 1 - c][r]).join(''));
}

function flip(g: Grid): Grid {
  return g.map(row => row.split('').reverse().join(''));
}

function variants(g: Grid): Grid[] {
  const out: Grid[] = [];
  let cur = g;
  for (let i = 0; i < 4; i++) {
    out.push(cur);
    out.push(flip(cur));
    cur = rotate(cur);
  }
  return out;
}

function buildRules(data: string): Map<string, Grid> {
  const rules = new Map<string, Grid>();
  for (const line of data.split('\n')) {
    const [from, to] = line.split(' => ');
    const fromGrid = toGrid(from);
    const toGridV = toGrid(to);
    for (const v of variants(fromGrid)) rules.set(toStr(v), toGridV);
  }
  return rules;
}

function step(grid: Grid, rules: Map<string, Grid>): Grid {
  const n = grid.length;
  const size = n % 2 === 0 ? 2 : 3;
  const blocks = n / size;
  const newSize = size + 1;
  const out: Grid = Array.from({ length: blocks * newSize }, () => '');
  for (let br = 0; br < blocks; br++) {
    for (let bc = 0; bc < blocks; bc++) {
      const block: Grid = [];
      for (let i = 0; i < size; i++) {
        block.push(grid[br * size + i].slice(bc * size, bc * size + size));
      }
      const replaced = rules.get(toStr(block))!;
      for (let i = 0; i < newSize; i++) {
        out[br * newSize + i] += replaced[i];
      }
    }
  }
  return out;
}

function iterate(data: string, rounds: number): number {
  const rules = buildRules(data);
  let grid: Grid = ['.#.', '..#', '###'];
  for (let i = 0; i < rounds; i++) grid = step(grid, rules);
  return grid.reduce((s, row) => s + (row.match(/#/g) || []).length, 0);
}

// space: O(g)
// time:  O(rounds * g)
function p1(data: string) {
  return iterate(data, 5);
}

// space: O(g)
// time:  O(rounds * g)
function p2(data: string) {
  return iterate(data, 18);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
