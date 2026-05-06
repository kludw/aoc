// https://adventofcode.com/2016/day/21
import { readFileSync } from 'fs';

function apply(line, s) {
  let m;
  if (m = line.match(/^swap position (\d+) with position (\d+)$/)) {
    const [a, b] = [+m[1], +m[2]];
    const arr = s.split('');
    [arr[a], arr[b]] = [arr[b], arr[a]];
    return arr.join('');
  }
  if (m = line.match(/^swap letter (\w) with letter (\w)$/)) {
    return s.split('').map(c => c === m[1] ? m[2] : c === m[2] ? m[1] : c).join('');
  }
  if (m = line.match(/^rotate (left|right) (\d+) steps?$/)) {
    const dir = m[1], n = +m[2] % s.length;
    return dir === 'left' ? s.slice(n) + s.slice(0, n) : s.slice(-n || s.length) + s.slice(0, s.length - n);
  }
  if (m = line.match(/^rotate based on position of letter (\w)$/)) {
    const i = s.indexOf(m[1]);
    const n = (1 + i + (i >= 4 ? 1 : 0)) % s.length;
    return s.slice(-n || s.length) + s.slice(0, s.length - n);
  }
  if (m = line.match(/^reverse positions (\d+) through (\d+)$/)) {
    const [a, b] = [+m[1], +m[2]];
    return s.slice(0, a) + s.slice(a, b + 1).split('').reverse().join('') + s.slice(b + 1);
  }
  if (m = line.match(/^move position (\d+) to position (\d+)$/)) {
    const [a, b] = [+m[1], +m[2]];
    const arr = s.split('');
    const [ch] = arr.splice(a, 1);
    arr.splice(b, 0, ch);
    return arr.join('');
  }
  throw new Error('bad line: ' + line);
}

// space: O(n)
// time:  O(n)
function p1(data) {
  let s = 'abcdefgh';
  for (const line of data.split('\n')) s = apply(line, s);
  return s;
}

// space: O(n!)
// time:  O(n! * n)
function p2(data) {
  // Brute force: try all permutations of fbgdceah and find one that scrambles to it
  const target = 'fbgdceah';
  const lines = data.split('\n');
  function* perms(arr, n = arr.length) {
    if (n <= 1) { yield arr.join(''); return; }
    for (let i = 0; i < n; i++) {
      yield* perms(arr, n - 1);
      const j = n % 2 === 0 ? i : 0;
      [arr[j], arr[n-1]] = [arr[n-1], arr[j]];
    }
  }
  for (const p of perms(target.split(''))) {
    let s = p;
    for (const line of lines) s = apply(line, s);
    if (s === target) return p;
  }
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
