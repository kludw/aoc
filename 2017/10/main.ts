// https://adventofcode.com/2017/day/10
import { readFileSync } from 'fs';

function round(list: number[], lengths: number[], state: { pos: number; skip: number }) {
  const n = list.length;
  for (const len of lengths) {
    for (let i = 0; i < len / 2; i++) {
      const a = (state.pos + i) % n;
      const b = (state.pos + len - 1 - i) % n;
      [list[a], list[b]] = [list[b], list[a]];
    }
    state.pos = (state.pos + len + state.skip) % n;
    state.skip++;
  }
}

export function knotHash(input: string): string {
  const lengths = [...input].map(c => c.charCodeAt(0)).concat([17, 31, 73, 47, 23]);
  const list = Array.from({ length: 256 }, (_, i) => i);
  const state = { pos: 0, skip: 0 };
  for (let i = 0; i < 64; i++) round(list, lengths, state);
  let hash = '';
  for (let i = 0; i < 16; i++) {
    let x = 0;
    for (let j = 0; j < 16; j++) x ^= list[i * 16 + j];
    hash += x.toString(16).padStart(2, '0');
  }
  return hash;
}

// space: O(n)
// time:  O(n * len)
function p1(data: string) {
  const lengths = data.split(',').map(Number);
  const list = Array.from({ length: 256 }, (_, i) => i);
  round(list, lengths, { pos: 0, skip: 0 });
  return list[0] * list[1];
}

// space: O(n)
// time:  O(n * 64 * len)
function p2(data: string) {
  return knotHash(data);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
