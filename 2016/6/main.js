// https://adventofcode.com/2016/day/6
import { readFileSync } from 'fs';

function decode(data, picker) {
  const lines = data.split('\n');
  const cols = lines[0].length;
  let result = '';
  for (let i = 0; i < cols; i++) {
    const counts = {};
    for (const line of lines) counts[line[i]] = (counts[line[i]] || 0) + 1;
    result += picker(Object.entries(counts));
  }
  return result;
}

// space: O(n)
// time:  O(n)
function p1(data) {
  return decode(data, entries => entries.sort((a, b) => b[1] - a[1])[0][0]);
}

// space: O(n)
// time:  O(n)
function p2(data) {
  return decode(data, entries => entries.sort((a, b) => a[1] - b[1])[0][0]);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
