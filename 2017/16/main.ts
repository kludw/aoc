// https://adventofcode.com/2017/day/16
import { readFileSync } from 'fs';

function dance(data: string, line: string[]): string[] {
  for (const move of data.split(',')) {
    const op = move[0];
    const arg = move.slice(1);
    if (op === 's') {
      const n = +arg;
      line = line.slice(-n).concat(line.slice(0, -n));
    } else if (op === 'x') {
      const [a, b] = arg.split('/').map(Number);
      [line[a], line[b]] = [line[b], line[a]];
    } else if (op === 'p') {
      const [a, b] = arg.split('/');
      const ai = line.indexOf(a), bi = line.indexOf(b);
      [line[ai], line[bi]] = [line[bi], line[ai]];
    }
  }
  return line;
}

// space: O(n)
// time:  O(m)
function p1(data: string) {
  return dance(data, 'abcdefghijklmnop'.split('')).join('');
}

// space: O(cycle)
// time:  O(m * cycle)
function p2(data: string) {
  let line = 'abcdefghijklmnop'.split('');
  const seen = new Map<string, number>();
  for (let i = 0; i < 1_000_000_000; i++) {
    const key = line.join('');
    if (seen.has(key)) {
      const cycle = i - seen.get(key)!;
      const remaining = (1_000_000_000 - i) % cycle;
      for (let j = 0; j < remaining; j++) line = dance(data, line);
      return line.join('');
    }
    seen.set(key, i);
    line = dance(data, line);
  }
  return line.join('');
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
