// https://adventofcode.com/2017/day/5
import { readFileSync } from 'fs';

function jumps(data: string, weird: boolean): number {
  const arr = data.split('\n').map(Number);
  let pc = 0, steps = 0;
  while (pc >= 0 && pc < arr.length) {
    const offset = arr[pc];
    arr[pc] += weird && offset >= 3 ? -1 : 1;
    pc += offset;
    steps++;
  }
  return steps;
}

// space: O(n)
// time:  O(steps)
function p1(data: string) {
  return jumps(data, false);
}

// space: O(n)
// time:  O(steps)
function p2(data: string) {
  return jumps(data, true);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
