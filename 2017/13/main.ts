// https://adventofcode.com/2017/day/13
import { readFileSync } from 'fs';

function parse(data: string): [number, number][] {
  return data.split('\n').map(line => line.split(': ').map(Number) as [number, number]);
}

// scanner at top of layer of range r at time t iff t % (2r-2) == 0
// space: O(n)
// time:  O(n)
function p1(data: string) {
  return parse(data).reduce((sum, [d, r]) => sum + (d % (2 * r - 2) === 0 ? d * r : 0), 0);
}

// space: O(n)
// time:  O(delay * n)
function p2(data: string) {
  const layers = parse(data);
  for (let delay = 0; ; delay++) {
    let caught = false;
    for (const [d, r] of layers) {
      if ((delay + d) % (2 * r - 2) === 0) { caught = true; break; }
    }
    if (!caught) return delay;
  }
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
