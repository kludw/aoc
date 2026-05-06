// https://adventofcode.com/2016/day/17
import { readFileSync } from 'fs';
import { createHash } from 'crypto';

const DIRS = [
  ['U', 0, -1],
  ['D', 0,  1],
  ['L', -1, 0],
  ['R',  1, 0],
];

function md5(s) {
  return createHash('md5').update(s).digest('hex');
}

function neighbors(passcode, x, y, path) {
  const h = md5(passcode + path).slice(0, 4);
  const out = [];
  for (let i = 0; i < 4; i++) {
    if ('bcdef'.includes(h[i])) {
      const [d, dx, dy] = DIRS[i];
      const nx = x + dx, ny = y + dy;
      if (nx >= 0 && nx < 4 && ny >= 0 && ny < 4) out.push([d, nx, ny]);
    }
  }
  return out;
}

// space: O(s)
// time:  O(s)
function p1(data) {
  let queue = [[0, 0, '']];
  while (queue.length) {
    const next = [];
    for (const [x, y, path] of queue) {
      if (x === 3 && y === 3) return path;
      for (const [d, nx, ny] of neighbors(data, x, y, path)) {
        next.push([nx, ny, path + d]);
      }
    }
    queue = next;
  }
}

// space: O(s)
// time:  O(s)
function p2(data) {
  let longest = 0;
  let queue = [[0, 0, '']];
  while (queue.length) {
    const next = [];
    for (const [x, y, path] of queue) {
      if (x === 3 && y === 3) {
        if (path.length > longest) longest = path.length;
        continue;
      }
      for (const [d, nx, ny] of neighbors(data, x, y, path)) {
        next.push([nx, ny, path + d]);
      }
    }
    queue = next;
  }
  return longest;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
