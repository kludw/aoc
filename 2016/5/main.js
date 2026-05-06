// https://adventofcode.com/2016/day/5
import { readFileSync } from 'fs';
import { createHash } from 'crypto';

function md5(s) {
  return createHash('md5').update(s).digest('hex');
}

// space: O(1)
// time:  O(k)  k = total hashes computed
function p1(data) {
  let pw = '', i = 0;
  while (pw.length < 8) {
    const h = md5(data + i);
    if (h.startsWith('00000')) pw += h[5];
    i++;
  }
  return pw;
}

// space: O(1)
// time:  O(k)
function p2(data) {
  const pw = Array(8).fill(null);
  let filled = 0, i = 0;
  while (filled < 8) {
    const h = md5(data + i);
    if (h.startsWith('00000')) {
      const pos = parseInt(h[5], 16);
      if (pos < 8 && pw[pos] === null) {
        pw[pos] = h[6];
        filled++;
      }
    }
    i++;
  }
  return pw.join('');
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
