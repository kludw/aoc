// https://adventofcode.com/2016/day/11
import { readFileSync } from 'fs';

function parse(data) {
  // returns array of pairs [chipFloor, genFloor] per element
  const elements = {};
  data.split('\n').forEach((line, floor) => {
    for (const m of line.matchAll(/a (\w+)(?:-compatible)? (generator|microchip)/g)) {
      const elem = m[1].replace(/^thulium$|^polonium$|^promethium$|^ruthenium$|^cobalt$|^.*$/, x => x);
      const slot = m[2] === 'generator' ? 1 : 0;
      (elements[elem] = elements[elem] || [null, null])[slot] = floor;
    }
  });
  return Object.values(elements);
}

function valid(pairs) {
  // For each floor, check chip safety: a chip is safe if its gen is on same floor, OR no gen on its floor
  const floors = [0, 1, 2, 3].map(() => ({ chips: [], gens: [] }));
  pairs.forEach(([cf, gf], i) => {
    floors[cf].chips.push(i);
    floors[gf].gens.push(i);
  });
  for (const { chips, gens } of floors) {
    if (gens.length === 0) continue;
    for (const c of chips) {
      if (!gens.includes(c)) return false;
    }
  }
  return true;
}

function key(elev, pairs) {
  // Canonical key: elevator + sorted [chip, gen] pairs
  const sorted = pairs.map(p => p.slice().sort((a, b) => a - b)).sort((a, b) => a[0] - b[0] || a[1] - b[1]);
  return elev + ':' + sorted.map(p => p.join(',')).join('|');
}

function bfs(pairs) {
  const total = pairs.length * 2;
  let queue = [[0, pairs, 0]];
  const seen = new Set([key(0, pairs)]);
  while (queue.length) {
    const next = [];
    for (const [elev, p, steps] of queue) {
      // Check goal: everything on floor 3
      if (p.every(([c, g]) => c === 3 && g === 3)) return steps;
      // Pick 1 or 2 items from current floor
      const items = [];
      p.forEach(([c, g], i) => {
        if (c === elev) items.push([i, 0]);
        if (g === elev) items.push([i, 1]);
      });
      const moves = [];
      for (let i = 0; i < items.length; i++) {
        moves.push([items[i]]);
        for (let j = i + 1; j < items.length; j++) {
          moves.push([items[i], items[j]]);
        }
      }
      for (const dir of [1, -1]) {
        const ne = elev + dir;
        if (ne < 0 || ne > 3) continue;
        for (const move of moves) {
          const np = p.map(x => x.slice());
          for (const [idx, slot] of move) np[idx][slot] = ne;
          if (!valid(np)) continue;
          const k = key(ne, np);
          if (seen.has(k)) continue;
          seen.add(k);
          next.push([ne, np, steps + 1]);
        }
      }
    }
    queue = next;
  }
}

// space: O(states)
// time:  O(states)
function p1(data) {
  return bfs(parse(data));
}

// space: O(states)
// time:  O(states)
function p2(data) {
  const pairs = parse(data);
  pairs.push([0, 0], [0, 0]);  // elerium and dilithium, both on floor 1
  return bfs(pairs);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
