// https://adventofcode.com/2017/day/19
import { readFileSync } from 'fs';

function walk(data: string): { letters: string; steps: number } {
  const grid = data.split('\n');
  let r = 0, c = grid[0].indexOf('|'), dr = 1, dc = 0;
  let letters = '', steps = 0;
  while (true) {
    const ch = grid[r]?.[c];
    if (!ch || ch === ' ') break;
    steps++;
    if (/[A-Z]/.test(ch)) letters += ch;
    if (ch === '+') {
      // turn: pick perpendicular direction with non-space cell
      if (dr !== 0) {
        if (grid[r]?.[c-1] && grid[r][c-1] !== ' ') { dr = 0; dc = -1; }
        else { dr = 0; dc = 1; }
      } else {
        if (grid[r-1]?.[c] && grid[r-1][c] !== ' ') { dr = -1; dc = 0; }
        else { dr = 1; dc = 0; }
      }
    }
    r += dr; c += dc;
  }
  return { letters, steps };
}

// space: O(n*m)
// time:  O(n*m)
function p1(data: string) {
  return walk(data).letters;
}

// space: O(n*m)
// time:  O(n*m)
function p2(data: string) {
  return walk(data).steps;
}

const data = readFileSync('input.txt', 'utf8');
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
