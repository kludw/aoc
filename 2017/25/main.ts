// https://adventofcode.com/2017/day/25
import { readFileSync } from 'fs';

type Action = { write: number; move: number; next: string };

function parse(data: string): { initial: string; steps: number; rules: Map<string, [Action, Action]> } {
  const blocks = data.split('\n\n');
  const initial = blocks[0].match(/Begin in state (\w)/)![1];
  const steps = +blocks[0].match(/(\d+) steps/)![1];
  const rules = new Map<string, [Action, Action]>();
  for (const block of blocks.slice(1)) {
    const lines = block.split('\n');
    const state = lines[0].match(/state (\w)/)![1];
    const parseAction = (start: number): Action => ({
      write: +lines[start + 1].match(/value (\d)/)![1],
      move: lines[start + 2].includes('right') ? 1 : -1,
      next: lines[start + 3].match(/state (\w)/)![1],
    });
    rules.set(state, [parseAction(1), parseAction(5)]);
  }
  return { initial, steps, rules };
}

// space: O(steps)
// time:  O(steps)
function p1(data: string) {
  const { initial, steps, rules } = parse(data);
  const tape = new Map<number, number>();
  let cursor = 0, state = initial;
  for (let i = 0; i < steps; i++) {
    const value = tape.get(cursor) || 0;
    const action = rules.get(state)![value];
    if (action.write) tape.set(cursor, 1); else tape.delete(cursor);
    cursor += action.move;
    state = action.next;
  }
  let count = 0;
  for (const v of tape.values()) if (v === 1) count++;
  return count;
}

// Day 25 has no part 2 — collecting all 50 stars unlocks the ending.
function p2(_data: string) { return null; }

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
