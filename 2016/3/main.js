// https://adventofcode.com/2016/day/3
import { readFileSync } from 'fs';

function rows(data) {
  return data.split('\n').map(l => l.trim().split(/\s+/).map(Number));
}

function valid([a, b, c]) {
  return a + b > c && a + c > b && b + c > a;
}

// space: O(n)
// time:  O(n)
function p1(data) {
  return rows(data).filter(valid).length;
}

// space: O(n)
// time:  O(n)
function p2(data) {
  const r = rows(data);
  let count = 0;
  for (let i = 0; i < r.length; i += 3) {
    for (let col = 0; col < 3; col++) {
      if (valid([r[i][col], r[i+1][col], r[i+2][col]])) count++;
    }
  }
  return count;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
