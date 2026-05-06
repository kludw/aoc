// https://adventofcode.com/2017/day/4
import { readFileSync } from 'fs';

// space: O(n)
// time:  O(n)
function p1(data: string) {
  return data.split('\n').filter(line => {
    const words = line.split(' ');
    return new Set(words).size === words.length;
  }).length;
}

// space: O(n)
// time:  O(n*m log m)
function p2(data: string) {
  return data.split('\n').filter(line => {
    const sorted = line.split(' ').map(w => w.split('').sort().join(''));
    return new Set(sorted).size === sorted.length;
  }).length;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
