// https://adventofcode.com/2017/day/14
import { readFileSync } from 'fs';

function knotHash(input: string): string {
  const lengths = [...input].map(c => c.charCodeAt(0)).concat([17, 31, 73, 47, 23]);
  const list = Array.from({ length: 256 }, (_, i) => i);
  let pos = 0, skip = 0;
  for (let r = 0; r < 64; r++) {
    for (const len of lengths) {
      for (let i = 0; i < len / 2; i++) {
        const a = (pos + i) % 256;
        const b = (pos + len - 1 - i) % 256;
        [list[a], list[b]] = [list[b], list[a]];
      }
      pos = (pos + len + skip) % 256;
      skip++;
    }
  }
  let hash = '';
  for (let i = 0; i < 16; i++) {
    let x = 0;
    for (let j = 0; j < 16; j++) x ^= list[i * 16 + j];
    hash += x.toString(16).padStart(2, '0');
  }
  return hash;
}

function buildGrid(key: string): number[][] {
  const grid: number[][] = [];
  for (let r = 0; r < 128; r++) {
    const hash = knotHash(`${key}-${r}`);
    const row: number[] = [];
    for (const c of hash) {
      const bits = parseInt(c, 16).toString(2).padStart(4, '0');
      for (const b of bits) row.push(+b);
    }
    grid.push(row);
  }
  return grid;
}

// space: O(n^2)
// time:  O(n^2 * hash)
function p1(data: string) {
  return buildGrid(data).flat().reduce((s, v) => s + v, 0);
}

// space: O(n^2)
// time:  O(n^2)
function p2(data: string) {
  const grid = buildGrid(data);
  const seen = Array.from({ length: 128 }, () => Array(128).fill(false));
  let groups = 0;
  for (let r = 0; r < 128; r++) {
    for (let c = 0; c < 128; c++) {
      if (grid[r][c] !== 1 || seen[r][c]) continue;
      groups++;
      const stack = [[r, c]];
      while (stack.length) {
        const [y, x] = stack.pop()!;
        if (y < 0 || y >= 128 || x < 0 || x >= 128 || seen[y][x] || grid[y][x] !== 1) continue;
        seen[y][x] = true;
        stack.push([y+1, x], [y-1, x], [y, x+1], [y, x-1]);
      }
    }
  }
  return groups;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
