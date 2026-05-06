// https://adventofcode.com/2017/day/15
import { readFileSync } from 'fs';

const MOD = 2147483647n;
const FA = 16807n, FB = 48271n;
const MASK = 0xFFFFn;

function parse(data: string): [bigint, bigint] {
  const lines = data.split('\n');
  return [BigInt(lines[0].split(' ').pop()!), BigInt(lines[1].split(' ').pop()!)];
}

// space: O(1)
// time:  O(40M)
function p1(data: string) {
  let [a, b] = parse(data);
  let count = 0;
  for (let i = 0; i < 40_000_000; i++) {
    a = (a * FA) % MOD;
    b = (b * FB) % MOD;
    if ((a & MASK) === (b & MASK)) count++;
  }
  return count;
}

// space: O(1)
// time:  O(5M)
function p2(data: string) {
  let [a, b] = parse(data);
  let count = 0;
  for (let i = 0; i < 5_000_000; i++) {
    do { a = (a * FA) % MOD; } while (a % 4n !== 0n);
    do { b = (b * FB) % MOD; } while (b % 8n !== 0n);
    if ((a & MASK) === (b & MASK)) count++;
  }
  return count;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
