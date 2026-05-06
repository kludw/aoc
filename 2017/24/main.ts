// https://adventofcode.com/2017/day/24
import { readFileSync } from 'fs';

function search(data: string): { strongest: number; longestStrength: number } {
  const components = data.split('\n').map(l => l.split('/').map(Number) as [number, number]);
  let strongest = 0, longest = 0, longestStrength = 0;

  function dfs(used: boolean[], port: number, strength: number, length: number) {
    if (strength > strongest) strongest = strength;
    if (length > longest || (length === longest && strength > longestStrength)) {
      longest = length;
      longestStrength = strength;
    }
    for (let i = 0; i < components.length; i++) {
      if (used[i]) continue;
      const [a, b] = components[i];
      if (a === port || b === port) {
        used[i] = true;
        dfs(used, a === port ? b : a, strength + a + b, length + 1);
        used[i] = false;
      }
    }
  }

  dfs(new Array(components.length).fill(false), 0, 0, 0);
  return { strongest, longestStrength };
}

// space: O(n)
// time:  O(2^n)
function p1(data: string) {
  return search(data).strongest;
}

// space: O(n)
// time:  O(2^n)
function p2(data: string) {
  return search(data).longestStrength;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
