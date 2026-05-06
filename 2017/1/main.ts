// https://adventofcode.com/2017/day/1
import { readFileSync } from 'fs';

function captcha(data: string, offset: number): number {
  let sum = 0;
  for (let i = 0; i < data.length; i++) {
    if (data[i] === data[(i + offset) % data.length]) sum += +data[i];
  }
  return sum;
}

// space: O(1)
// time:  O(n)
function p1(data: string) {
  return captcha(data, 1);
}

// space: O(1)
// time:  O(n)
function p2(data: string) {
  return captcha(data, data.length / 2);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
