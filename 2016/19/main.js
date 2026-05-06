// https://adventofcode.com/2016/day/19
import { readFileSync } from 'fs';

// space: O(1)
// time:  O(log n)
function p1(data) {
  // Classic Josephus with k=2: J(n) = 2L + 1 where n = 2^m + L
  const n = +data;
  const m = Math.floor(Math.log2(n));
  const L = n - 2 ** m;
  return 2 * L + 1;
}

// space: O(1)
// time:  O(1)
function p2(data) {
  // Variant: elf opposite (round down for even sizes, round up for odd)
  // Pattern: largest 3^k <= n. If n == 3^k → answer = n.
  // Else if n <= 2 * 3^k → answer = n - 3^k
  // Else → answer = 2*n - 3 * 3^k
  const n = +data;
  let p = 1;
  while (p * 3 < n) p *= 3;
  if (n === p) return n;
  if (n - p <= p) return n - p;
  return 2 * n - 3 * p;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
