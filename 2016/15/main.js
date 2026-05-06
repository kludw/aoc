// https://adventofcode.com/2016/day/15
import { readFileSync } from 'fs';

function parse(data) {
  return data.split('\n').map(line => {
    const m = line.match(/Disc #(\d+) has (\d+) positions; at time=0, it is at position (\d+)/);
    return { idx: +m[1], size: +m[2], start: +m[3] };
  });
}

function findTime(discs) {
  // Find smallest t such that for every disc: (start + idx + t) % size === 0
  for (let t = 0; ; t++) {
    if (discs.every(d => (d.start + d.idx + t) % d.size === 0)) return t;
  }
}

// space: O(n)
// time:  O(t)
function p1(data) {
  return findTime(parse(data));
}

// space: O(n)
// time:  O(t)
function p2(data) {
  const discs = parse(data);
  discs.push({ idx: discs.length + 1, size: 11, start: 0 });
  return findTime(discs);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
