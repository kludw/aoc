// https://adventofcode.com/2017/day/7
import { readFileSync } from 'fs';

type Node = { name: string; weight: number; children: string[] };

function parse(data: string): Map<string, Node> {
  const nodes = new Map<string, Node>();
  for (const line of data.split('\n')) {
    const m = line.match(/^(\w+) \((\d+)\)(?: -> (.+))?$/)!;
    nodes.set(m[1], { name: m[1], weight: +m[2], children: m[3] ? m[3].split(', ') : [] });
  }
  return nodes;
}

function root(nodes: Map<string, Node>): string {
  const childOf = new Set<string>();
  for (const n of nodes.values()) for (const c of n.children) childOf.add(c);
  for (const name of nodes.keys()) if (!childOf.has(name)) return name;
  throw new Error();
}

// space: O(n)
// time:  O(n)
function p1(data: string) {
  return root(parse(data));
}

// space: O(n)
// time:  O(n)
function p2(data: string) {
  const nodes = parse(data);
  const totalWeight = (name: string): number => {
    const n = nodes.get(name)!;
    return n.weight + n.children.reduce((s, c) => s + totalWeight(c), 0);
  };
  // Find unbalanced node, return what its weight should be
  let answer = -1;
  const find = (name: string, expected: number) => {
    const n = nodes.get(name)!;
    const childWeights = n.children.map(c => ({ c, w: totalWeight(c) }));
    const counts: Record<number, number> = {};
    for (const { w } of childWeights) counts[w] = (counts[w] || 0) + 1;
    const odd = childWeights.find(x => counts[x.w] === 1);
    if (!odd) {
      // This node itself is the odd one
      const siblingsTotal = childWeights.reduce((s, x) => s + x.w, 0);
      answer = expected - siblingsTotal;
      return;
    }
    const correct = childWeights.find(x => counts[x.w] > 1)!.w;
    find(odd.c, correct);
  };
  find(root(nodes), 0);
  return answer;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
