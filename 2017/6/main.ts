// https://adventofcode.com/2017/day/6
import { readFileSync } from 'fs';

function cycle(data: string): { steps: number; loop: number } {
  const banks = data.split(/\s+/).map(Number);
  const seen = new Map<string, number>();
  let steps = 0;
  while (true) {
    const key = banks.join(',');
    if (seen.has(key)) return { steps, loop: steps - seen.get(key)! };
    seen.set(key, steps);
    let max = 0, idx = 0;
    for (let i = 0; i < banks.length; i++) {
      if (banks[i] > max) { max = banks[i]; idx = i; }
    }
    banks[idx] = 0;
    for (let i = 0; i < max; i++) banks[(idx + 1 + i) % banks.length]++;
    steps++;
  }
}

// space: O(s)
// time:  O(s * n)
function p1(data: string) {
  return cycle(data).steps;
}

// space: O(s)
// time:  O(s * n)
function p2(data: string) {
  return cycle(data).loop;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
