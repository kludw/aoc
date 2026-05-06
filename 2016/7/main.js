// https://adventofcode.com/2016/day/7
import { readFileSync } from 'fs';

function split(line) {
  // returns { supernets: [], hypernets: [] }
  const supernets = [], hypernets = [];
  let buf = '', inHyper = false;
  for (const c of line) {
    if (c === '[') { supernets.push(buf); buf = ''; inHyper = true; }
    else if (c === ']') { hypernets.push(buf); buf = ''; inHyper = false; }
    else buf += c;
  }
  supernets.push(buf);
  return { supernets, hypernets };
}

function hasAbba(s) {
  for (let i = 0; i < s.length - 3; i++) {
    if (s[i] !== s[i+1] && s[i] === s[i+3] && s[i+1] === s[i+2]) return true;
  }
  return false;
}

function getAbas(s) {
  const out = [];
  for (let i = 0; i < s.length - 2; i++) {
    if (s[i] !== s[i+1] && s[i] === s[i+2]) out.push(s.slice(i, i+3));
  }
  return out;
}

// space: O(n)
// time:  O(n)
function p1(data) {
  return data.split('\n').filter(line => {
    const { supernets, hypernets } = split(line);
    return supernets.some(hasAbba) && !hypernets.some(hasAbba);
  }).length;
}

// space: O(n)
// time:  O(n)
function p2(data) {
  return data.split('\n').filter(line => {
    const { supernets, hypernets } = split(line);
    const abas = supernets.flatMap(getAbas);
    return abas.some(aba => {
      const bab = aba[1] + aba[0] + aba[1];
      return hypernets.some(h => h.includes(bab));
    });
  }).length;
}

const data = readFileSync('input.txt', 'utf8').trim();
console.log(`1: ${p1(data)}`);
console.log(`2: ${p2(data)}`);
