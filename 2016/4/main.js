// https://adventofcode.com/2016/day/4
import { readFileSync } from 'fs';

function parseRoom(line) {
  const m = line.match(/^([a-z-]+)-(\d+)\[([a-z]{5})\]$/);
  return { name: m[1], sector: +m[2], checksum: m[3] };
}

function isReal({ name, checksum }) {
  const counts = {};
  for (const c of name.replace(/-/g, '')) counts[c] = (counts[c] || 0) + 1;
  const top5 = Object.entries(counts)
    .sort((a, b) => b[1] - a[1] || a[0].localeCompare(b[0]))
    .slice(0, 5)
    .map(e => e[0])
    .join('');
  return top5 === checksum;
}

function shift(name, n) {
  return name.split('').map(c => {
    if (c === '-') return ' ';
    return String.fromCharCode((c.charCodeAt(0) - 97 + n) % 26 + 97);
  }).join('');
}

// space: O(n)
// time:  O(n)
function p1(data) {
  return data.split('\n').map(parseRoom).filter(isReal).reduce((s, r) => s + r.sector, 0);
}

// space: O(n)
// time:  O(n)
function p2(data) {
  for (const room of data.split('\n').map(parseRoom).filter(isReal)) {
    const decrypted = shift(room.name, room.sector);
    if (decrypted.includes('northpole')) return room.sector;
  }
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
