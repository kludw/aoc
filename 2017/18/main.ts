// https://adventofcode.com/2017/day/18
import { readFileSync } from 'fs';

// space: O(n)
// time:  O(steps)
function p1(data: string) {
  const program = data.split('\n').map(l => l.split(' '));
  const reg: Record<string, number> = {};
  const val = (x: string) => isNaN(+x) ? (reg[x] || 0) : +x;
  let pc = 0, lastSnd = 0;
  while (pc >= 0 && pc < program.length) {
    const [op, x, y] = program[pc];
    switch (op) {
      case 'snd': lastSnd = val(x); break;
      case 'set': reg[x] = val(y); break;
      case 'add': reg[x] = (reg[x] || 0) + val(y); break;
      case 'mul': reg[x] = (reg[x] || 0) * val(y); break;
      case 'mod': reg[x] = (reg[x] || 0) % val(y); break;
      case 'rcv': if (val(x) !== 0) return lastSnd; break;
      case 'jgz': if (val(x) > 0) { pc += val(y); continue; } break;
    }
    pc++;
  }
}

// space: O(n)
// time:  O(steps)
function p2(data: string) {
  const program = data.split('\n').map(l => l.split(' '));
  const reg = [{ p: 0 }, { p: 1 }] as Record<string, number>[];
  const queues: number[][] = [[], []];
  const pcs = [0, 0];
  const blocked = [false, false];
  let sent1 = 0;

  const val = (i: number, x: string) => isNaN(+x) ? (reg[i][x] || 0) : +x;
  const stepProgram = (i: number): boolean => {
    const pc = pcs[i];
    if (pc < 0 || pc >= program.length) { blocked[i] = true; return false; }
    const [op, x, y] = program[pc];
    switch (op) {
      case 'snd': queues[1 - i].push(val(i, x)); if (i === 1) sent1++; break;
      case 'set': reg[i][x] = val(i, y); break;
      case 'add': reg[i][x] = (reg[i][x] || 0) + val(i, y); break;
      case 'mul': reg[i][x] = (reg[i][x] || 0) * val(i, y); break;
      case 'mod': reg[i][x] = (reg[i][x] || 0) % val(i, y); break;
      case 'rcv':
        if (queues[i].length === 0) { blocked[i] = true; return false; }
        reg[i][x] = queues[i].shift()!;
        break;
      case 'jgz': if (val(i, x) > 0) { pcs[i] += val(i, y); return true; } break;
    }
    pcs[i]++;
    blocked[i] = false;
    return true;
  };

  while (!(blocked[0] && blocked[1])) {
    stepProgram(0);
    stepProgram(1);
  }
  return sent1;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
