// https://adventofcode.com/2017/day/23
import { readFileSync } from 'fs';

// space: O(n)
// time:  O(steps)
function p1(data: string) {
  const program = data.split('\n').map(l => l.split(' '));
  const reg: Record<string, number> = { a: 0, b: 0, c: 0, d: 0, e: 0, f: 0, g: 0, h: 0 };
  const val = (x: string) => isNaN(+x) ? reg[x] : +x;
  let pc = 0, mulCount = 0;
  while (pc >= 0 && pc < program.length) {
    const [op, x, y] = program[pc];
    switch (op) {
      case 'set': reg[x] = val(y); break;
      case 'sub': reg[x] -= val(y); break;
      case 'mul': reg[x] *= val(y); mulCount++; break;
      case 'jnz': if (val(x) !== 0) { pc += val(y); continue; } break;
    }
    pc++;
  }
  return mulCount;
}

// Decoded: counts composite numbers in [b, c] step 17
// space: O(1)
// time:  O((c-b)/17 * sqrt(b))
function p2(data: string) {
  // From input: b = 99*100 + 100000 = 109900, c = 109900 + 17000 = 126900
  const b = 109900, c = 126900;
  let h = 0;
  for (let n = b; n <= c; n += 17) {
    let composite = false;
    for (let i = 2; i * i <= n; i++) {
      if (n % i === 0) { composite = true; break; }
    }
    if (composite) h++;
  }
  return h;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
