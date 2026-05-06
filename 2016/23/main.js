// https://adventofcode.com/2016/day/23
import { readFileSync } from 'fs';

const TOGGLE = { inc: 'dec', dec: 'inc', tgl: 'inc', cpy: 'jnz', jnz: 'cpy' };

function run(data, init) {
  const program = data.split('\n').map(l => l.split(' '));
  const reg = { a: 0, b: 0, c: 0, d: 0, ...init };
  const val = x => isNaN(+x) ? reg[x] : +x;
  let pc = 0;
  while (pc < program.length) {
    const [op, x, y] = program[pc];

    // Optimization: detect multiplication patterns
    // cpy <X> c; inc a; dec c; jnz c -2; dec d; jnz d -5  ⇒ a += X * d
    if (op === 'cpy' && pc + 5 < program.length) {
      const seq = program.slice(pc, pc + 6).map(p => p.join(' '));
      const m = seq[0].match(/^cpy (\S+) (\S+)$/);
      if (m && seq[1] === `inc ${reg.a !== undefined ? 'a' : 'a'}` || true) {
        // Pattern: cpy X Y / inc a / dec Y / jnz Y -2 / dec D / jnz D -5
        const re = [
          /^cpy (\S+) (\S+)$/,
          /^inc (\S+)$/,
          /^dec (\S+)$/,
          /^jnz (\S+) -2$/,
          /^dec (\S+)$/,
          /^jnz (\S+) -5$/,
        ];
        const matches = seq.map((s, i) => s.match(re[i]));
        if (matches.every(m => m)) {
          const [_, X, Y] = matches[0];
          const A = matches[1][1];
          if (matches[2][1] === Y && matches[3][1] === Y) {
            const D = matches[4][1];
            if (matches[5][1] === D) {
              reg[A] += val(X) * val(D);
              reg[Y] = 0;
              reg[D] = 0;
              pc += 6;
              continue;
            }
          }
        }
      }
    }

    if (op === 'cpy') {
      if (typeof y === 'string' && isNaN(+y)) reg[y] = val(x);
    } else if (op === 'inc') {
      if (isNaN(+x)) reg[x]++;
    } else if (op === 'dec') {
      if (isNaN(+x)) reg[x]--;
    } else if (op === 'jnz') {
      if (val(x) !== 0) { pc += val(y); continue; }
    } else if (op === 'tgl') {
      const target = pc + val(x);
      if (target >= 0 && target < program.length) {
        program[target][0] = TOGGLE[program[target][0]];
      }
    }
    pc++;
  }
  return reg.a;
}

// space: O(n)
// time:  O(steps)
function p1(data) {
  return run(data, { a: 7 });
}

// space: O(n)
// time:  O(steps) with mul optimization
function p2(data) {
  return run(data, { a: 12 });
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
