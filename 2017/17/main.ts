// https://adventofcode.com/2017/day/17
import { readFileSync } from 'fs';

// space: O(n)
// time:  O(n^2)
function p1(data: string) {
  const step = +data;
  const buf = [0];
  let pos = 0;
  for (let i = 1; i <= 2017; i++) {
    pos = (pos + step) % buf.length + 1;
    buf.splice(pos, 0, i);
  }
  return buf[(pos + 1) % buf.length];
}

// 0 always stays at index 0; we just need the value inserted right after position 0
// space: O(1)
// time:  O(50M)
function p2(data: string) {
  const step = +data;
  let pos = 0, after0 = 0;
  for (let i = 1; i <= 50_000_000; i++) {
    pos = (pos + step) % i + 1;
    if (pos === 1) after0 = i;
  }
  return after0;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
