// https://adventofcode.com/2016/day/20
import { readFileSync } from 'fs';

function merged(data) {
  const ranges = data.split('\n')
    .map(l => l.split('-').map(Number))
    .sort((a, b) => a[0] - b[0]);
  const out = [];
  for (const [lo, hi] of ranges) {
    if (out.length && lo <= out[out.length-1][1] + 1) {
      out[out.length-1][1] = Math.max(out[out.length-1][1], hi);
    } else {
      out.push([lo, hi]);
    }
  }
  return out;
}

// space: O(n)
// time:  O(n log n)
function p1(data) {
  return merged(data)[0][1] + 1;
}

// space: O(n)
// time:  O(n log n)
function p2(data) {
  const m = merged(data);
  let allowed = 4294967296;  // 2^32
  for (const [lo, hi] of m) allowed -= hi - lo + 1;
  return allowed;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
