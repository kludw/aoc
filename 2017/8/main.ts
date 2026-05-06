// https://adventofcode.com/2017/day/8
import { readFileSync } from 'fs';

function run(data: string): { final: number; peak: number } {
  const reg: Record<string, number> = {};
  let peak = -Infinity;
  for (const line of data.split('\n')) {
    const [r, op, n, , cr, cmp, cv] = line.split(' ');
    const a = reg[cr] || 0, b = +cv;
    let cond = false;
    switch (cmp) {
      case '>':  cond = a >  b; break;
      case '<':  cond = a <  b; break;
      case '>=': cond = a >= b; break;
      case '<=': cond = a <= b; break;
      case '==': cond = a === b; break;
      case '!=': cond = a !== b; break;
    }
    if (cond) {
      reg[r] = (reg[r] || 0) + (op === 'inc' ? +n : -+n);
      if (reg[r] > peak) peak = reg[r];
    }
  }
  return { final: Math.max(...Object.values(reg)), peak };
}

// space: O(n)
// time:  O(n)
function p1(data: string) {
  return run(data).final;
}

// space: O(n)
// time:  O(n)
function p2(data: string) {
  return run(data).peak;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
