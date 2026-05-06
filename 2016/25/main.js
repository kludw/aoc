// https://adventofcode.com/2016/day/25
import { readFileSync } from 'fs';

function tryA(program, a, maxOutputs) {
  const reg = { a, b: 0, c: 0, d: 0 };
  const val = x => isNaN(+x) ? reg[x] : +x;
  const outs = [];
  let pc = 0, expected = 0;
  let steps = 0;
  while (pc < program.length && steps++ < 5_000_000) {
    const [op, x, y] = program[pc];
    if (op === 'cpy') { if (isNaN(+y)) reg[y] = val(x); pc++; }
    else if (op === 'inc') { reg[x]++; pc++; }
    else if (op === 'dec') { reg[x]--; pc++; }
    else if (op === 'jnz') { if (val(x) !== 0) pc += val(y); else pc++; }
    else if (op === 'out') {
      const v = val(x);
      if (v !== expected) return false;
      expected = 1 - expected;
      outs.push(v);
      if (outs.length >= maxOutputs) return true;
      pc++;
    }
  }
  return outs.length >= maxOutputs;
}

// space: O(n)
// time:  O(a * steps)
function p1(data) {
  const program = data.split('\n').map(l => l.split(' '));
  for (let a = 1; ; a++) {
    if (tryA(program, a, 100)) return a;
  }
}

// Day 25 has no part 2 — collecting all 50 stars unlocks it.
function p2(data) { return null; }

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
