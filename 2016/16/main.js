// https://adventofcode.com/2016/day/16
import { readFileSync } from 'fs';

function fill(seed, len) {
  let a = seed;
  while (a.length < len) {
    let b = '';
    for (let i = a.length - 1; i >= 0; i--) b += a[i] === '0' ? '1' : '0';
    a = a + '0' + b;
  }
  return a.slice(0, len);
}

function checksum(s) {
  while (s.length % 2 === 0) {
    let next = '';
    for (let i = 0; i < s.length; i += 2) next += s[i] === s[i+1] ? '1' : '0';
    s = next;
  }
  return s;
}

// space: O(L)
// time:  O(L)
function p1(data) {
  return checksum(fill(data, 272));
}

// space: O(L)
// time:  O(L)
function p2(data) {
  return checksum(fill(data, 35651584));
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
