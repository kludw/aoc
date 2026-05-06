// https://adventofcode.com/2017/day/12
import { readFileSync } from 'fs';

function parse(data: string): Map<number, number[]> {
  const adj = new Map<number, number[]>();
  for (const line of data.split('\n')) {
    const [a, rest] = line.split(' <-> ');
    adj.set(+a, rest.split(', ').map(Number));
  }
  return adj;
}

function reach(adj: Map<number, number[]>, start: number): Set<number> {
  const seen = new Set<number>([start]);
  const queue = [start];
  while (queue.length) {
    const n = queue.shift()!;
    for (const next of adj.get(n)!) {
      if (!seen.has(next)) { seen.add(next); queue.push(next); }
    }
  }
  return seen;
}

// space: O(n)
// time:  O(n)
function p1(data: string) {
  return reach(parse(data), 0).size;
}

// space: O(n)
// time:  O(n)
function p2(data: string) {
  const adj = parse(data);
  const seen = new Set<number>();
  let groups = 0;
  for (const n of adj.keys()) {
    if (seen.has(n)) continue;
    const group = reach(adj, n);
    for (const x of group) seen.add(x);
    groups++;
  }
  return groups;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
