// https://adventofcode.com/2016/day/12
import { readFileSync } from 'fs';

function run(data, init = {}) {
  const program = data.split('\n').map(l => l.split(' '));
  const reg = { a: 0, b: 0, c: 0, d: 0, ...init };
  const val = x => isNaN(+x) ? reg[x] : +x;
  let pc = 0;
  while (pc < program.length) {
    const [op, x, y] = program[pc];
    if (op === 'cpy') reg[y] = val(x);
    else if (op === 'inc') reg[x]++;
    else if (op === 'dec') reg[x]--;
    else if (op === 'jnz') { if (val(x) !== 0) { pc += val(y); continue; } }
    pc++;
  }
  return reg.a;
}

// space: O(n)
// time:  O(steps)
function p1(data) {
  return run(data);
}

// space: O(n)
// time:  O(steps)
function p2(data) {
  return run(data, { c: 1 });
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
