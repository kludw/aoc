# https://adventofcode.com/2015/day/5

VOWELS = set('aeiou')
BAD = ('ab', 'cd', 'pq', 'xy')

def nice1(s):
    if any(b in s for b in BAD):
        return False
    if sum(c in VOWELS for c in s) < 3:
        return False
    return any(s[i] == s[i+1] for i in range(len(s) - 1))

def nice2(s):
    pair = any(s[i:i+2] in s[i+2:] for i in range(len(s) - 1))
    repeat = any(s[i] == s[i+2] for i in range(len(s) - 2))
    return pair and repeat

# space: O(1)
# time:  O(n*m) n=lines, m=line length
def p1(data):
    return sum(1 for line in data.splitlines() if nice1(line))

# space: O(1)
# time:  O(n*m^2)
def p2(data):
    return sum(1 for line in data.splitlines() if nice2(line))

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
