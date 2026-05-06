// https://adventofcode.com/2016/day/10
import { readFileSync } from 'fs';

function simulate(data) {
  const bots = {};   // bot id -> chips[]
  const outputs = {};
  const rules = {};  // bot id -> { low: [type, id], high: [type, id] }
  const initial = [];

  for (const line of data.split('\n')) {
    let m;
    if (m = line.match(/^value (\d+) goes to bot (\d+)$/)) {
      initial.push([+m[2], +m[1]]);
    } else if (m = line.match(/^bot (\d+) gives low to (bot|output) (\d+) and high to (bot|output) (\d+)$/)) {
      rules[+m[1]] = { low: [m[2], +m[3]], high: [m[4], +m[5]] };
    }
  }

  const give = (id, val) => {
    (bots[id] = bots[id] || []).push(val);
  };
  for (const [id, val] of initial) give(id, val);

  let answer1 = null;

  while (true) {
    const ready = Object.keys(bots).find(id => bots[id].length === 2);
    if (ready === undefined) break;
    const id = +ready;
    const [a, b] = bots[id].sort((x, y) => x - y);
    if (a === 17 && b === 61) answer1 = id;
    bots[id] = [];
    const r = rules[id];
    for (const [val, [type, target]] of [[a, r.low], [b, r.high]]) {
      if (type === 'bot') give(target, val);
      else (outputs[target] = outputs[target] || []).push(val);
    }
  }

  return { answer1, outputs };
}

// space: O(n)
// time:  O(n)
function p1(data) {
  return simulate(data).answer1;
}

// space: O(n)
// time:  O(n)
function p2(data) {
  const { outputs } = simulate(data);
  return outputs[0][0] * outputs[1][0] * outputs[2][0];
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
