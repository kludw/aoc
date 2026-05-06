// https://adventofcode.com/2017/day/11
import { readFileSync } from 'fs';

// Use cube coordinates: x + y + z = 0
const DIRS: Record<string, [number, number, number]> = {
  n:  [ 0,  1, -1],
  s:  [ 0, -1,  1],
  ne: [ 1,  0, -1],
  sw: [-1,  0,  1],
  nw: [-1,  1,  0],
  se: [ 1, -1,  0],
};

function hexDist(x: number, y: number, z: number): number {
  return (Math.abs(x) + Math.abs(y) + Math.abs(z)) / 2;
}

function walk(data: string): { final: number; max: number } {
  let x = 0, y = 0, z = 0, max = 0;
  for (const step of data.split(',')) {
    const [dx, dy, dz] = DIRS[step];
    x += dx; y += dy; z += dz;
    max = Math.max(max, hexDist(x, y, z));
  }
  return { final: hexDist(x, y, z), max };
}

// space: O(1)
// time:  O(n)
function p1(data: string) {
  return walk(data).final;
}

// space: O(1)
// time:  O(n)
function p2(data: string) {
  return walk(data).max;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
