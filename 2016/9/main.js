// https://adventofcode.com/2016/day/9
import { readFileSync } from 'fs';

function decompressLen(s, recurse) {
  let i = 0, len = 0;
  while (i < s.length) {
    if (s[i] === '(') {
      const close = s.indexOf(')', i);
      const [n, times] = s.slice(i + 1, close).split('x').map(Number);
      const segment = s.slice(close + 1, close + 1 + n);
      len += recurse ? decompressLen(segment, true) * times : n * times;
      i = close + 1 + n;
    } else {
      len++;
      i++;
    }
  }
  return len;
}

// space: O(1)
// time:  O(n)
function p1(data) {
  return decompressLen(data, false);
}

// space: O(d) d = recursion depth
// time:  O(n) per level
function p2(data) {
  return decompressLen(data, true);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
