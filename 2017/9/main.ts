// https://adventofcode.com/2017/day/9
import { readFileSync } from 'fs';

function process(data: string): { score: number; garbage: number } {
  let score = 0, depth = 0, garbage = 0, inGarbage = false;
  for (let i = 0; i < data.length; i++) {
    const c = data[i];
    if (inGarbage) {
      if (c === '!') i++;
      else if (c === '>') inGarbage = false;
      else garbage++;
    } else {
      if (c === '{') { depth++; }
      else if (c === '}') { score += depth; depth--; }
      else if (c === '<') inGarbage = true;
    }
  }
  return { score, garbage };
}

// space: O(1)
// time:  O(n)
function p1(data: string) {
  return process(data).score;
}

// space: O(1)
// time:  O(n)
function p2(data: string) {
  return process(data).garbage;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
