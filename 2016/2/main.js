// https://adventofcode.com/2016/day/2
import { readFileSync } from 'fs';

const DIRS = { U: [-1, 0], D: [1, 0], L: [0, -1], R: [0, 1] };

function code(data, pad, start) {
  let [r, c] = start;
  let result = '';
  for (const line of data.split('\n')) {
    for (const ch of line) {
      const [dr, dc] = DIRS[ch];
      const nr = r + dr, nc = c + dc;
      if (pad[nr]?.[nc] && pad[nr][nc] !== ' ') {
        r = nr; c = nc;
      }
    }
    result += pad[r][c];
  }
  return result;
}

// space: O(1)
// time:  O(n)
function p1(data) {
  const pad = ['123', '456', '789'];
  return code(data, pad, [1, 1]);
}

// space: O(1)
// time:  O(n)
function p2(data) {
  const pad = [
    '  1  ',
    ' 234 ',
    '56789',
    ' ABC ',
    '  D  ',
  ];
  return code(data, pad, [2, 0]);
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
