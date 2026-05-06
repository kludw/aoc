// https://adventofcode.com/2017/day/20
import { readFileSync } from 'fs';

type Vec3 = [number, number, number];
type Particle = { p: Vec3; v: Vec3; a: Vec3 };

function parse(data: string): Particle[] {
  return data.split('\n').map(line => {
    const nums = [...line.matchAll(/-?\d+/g)].map(m => +m[0]);
    return {
      p: [nums[0], nums[1], nums[2]] as Vec3,
      v: [nums[3], nums[4], nums[5]] as Vec3,
      a: [nums[6], nums[7], nums[8]] as Vec3,
    };
  });
}

const manhattan = (v: Vec3) => Math.abs(v[0]) + Math.abs(v[1]) + Math.abs(v[2]);

// space: O(n)
// time:  O(n)  (smallest acceleration wins long-term)
function p1(data: string) {
  const particles = parse(data);
  let best = 0, bestA = Infinity, bestV = Infinity, bestP = Infinity;
  particles.forEach((pt, i) => {
    const aMag = manhattan(pt.a);
    const vMag = manhattan(pt.v);
    const pMag = manhattan(pt.p);
    if (aMag < bestA || (aMag === bestA && vMag < bestV) ||
        (aMag === bestA && vMag === bestV && pMag < bestP)) {
      best = i; bestA = aMag; bestV = vMag; bestP = pMag;
    }
  });
  return best;
}

// space: O(n)
// time:  O(n^2 * iterations)
function p2(data: string) {
  let particles = parse(data).map((p, i) => ({ ...p, id: i, alive: true }));
  for (let t = 0; t < 200; t++) {
    for (const p of particles) {
      for (let k = 0; k < 3; k++) { p.v[k] += p.a[k]; p.p[k] += p.v[k]; }
    }
    const positions = new Map<string, number[]>();
    for (const p of particles) {
      if (!p.alive) continue;
      const key = p.p.join(',');
      (positions.get(key) || positions.set(key, []).get(key)!).push(p.id);
    }
    for (const ids of positions.values()) {
      if (ids.length > 1) for (const id of ids) particles.find(p => p.id === id)!.alive = false;
    }
  }
  return particles.filter(p => p.alive).length;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
