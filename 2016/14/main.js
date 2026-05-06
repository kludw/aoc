// https://adventofcode.com/2016/day/14
import { readFileSync } from 'fs';
import { createHash } from 'crypto';

function md5(s) {
  return createHash('md5').update(s).digest('hex');
}

function findKeys(salt, stretch) {
  const cache = [];
  const get = i => {
    while (cache.length <= i) {
      let h = md5(salt + cache.length);
      for (let s = 0; s < stretch; s++) h = md5(h);
      cache.push(h);
    }
    return cache[i];
  };
  const keys = [];
  let i = 0;
  while (keys.length < 64) {
    const h = get(i);
    const tm = h.match(/(.)\1\1/);
    if (tm) {
      const ch = tm[1];
      const five = ch.repeat(5);
      for (let j = 1; j <= 1000; j++) {
        if (get(i + j).includes(five)) {
          keys.push(i);
          break;
        }
      }
    }
    i++;
  }
  return keys[63];
}

// space: O(k)  k = hashes computed
// time:  O(k)
function p1(data) {
  return findKeys(data, 0);
}

// space: O(k)
// time:  O(k * 2017)
function p2(data) {
  return findKeys(data, 2016);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
