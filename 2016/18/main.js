// https://adventofcode.com/2016/day/18
import { readFileSync } from 'fs';

function countSafe(row, rows) {
  let safe = 0;
  for (let i = 0; i < row.length; i++) safe += row[i] === '.' ? 1 : 0;
  for (let r = 1; r < rows; r++) {
    let next = '';
    for (let i = 0; i < row.length; i++) {
      const l = i > 0 ? row[i-1] : '.';
      const c = row[i];
      const rt = i < row.length - 1 ? row[i+1] : '.';
      const trap = (l === '^' && c === '^' && rt !== '^') ||
                   (c === '^' && rt === '^' && l !== '^') ||
                   (l === '^' && c !== '^' && rt !== '^') ||
                   (rt === '^' && c !== '^' && l !== '^');
      next += trap ? '^' : '.';
      if (!trap) safe++;
    }
    row = next;
  }
  return safe;
}

// space: O(w)
// time:  O(w * rows)
function p1(data) {
  return countSafe(data, 40);
}

// space: O(w)
// time:  O(w * rows)
function p2(data) {
  return countSafe(data, 400000);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
