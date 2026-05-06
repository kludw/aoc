// https://adventofcode.com/2017/day/2
import { readFileSync } from 'fs';

function rows(data: string): number[][] {
  return data.split('\n').map(l => l.split(/\s+/).map(Number));
}

// space: O(n)
// time:  O(n)
function p1(data: string) {
  return rows(data).reduce((s, r) => s + Math.max(...r) - Math.min(...r), 0);
}

// space: O(n)
// time:  O(n*m^2)
function p2(data: string) {
  let total = 0;
  for (const row of rows(data)) {
    outer: for (let i = 0; i < row.length; i++) {
      for (let j = 0; j < row.length; j++) {
        if (i !== j && row[i] % row[j] === 0) {
          total += row[i] / row[j];
          break outer;
        }
      }
    }
  }
  return total;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
