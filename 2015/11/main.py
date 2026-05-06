# https://adventofcode.com/2015/day/11

FORBIDDEN = set('iol')

def increment(pw):
    chars = list(pw)
    i = len(chars) - 1
    while i >= 0:
        if chars[i] == 'z':
            chars[i] = 'a'
            i -= 1
        else:
            chars[i] = chr(ord(chars[i]) + 1)
            # skip forbidden chars to save iterations
            if chars[i] in FORBIDDEN:
                chars[i] = chr(ord(chars[i]) + 1)
            break
    return ''.join(chars)

def valid(pw):
    if any(c in FORBIDDEN for c in pw):
        return False
    if not any(ord(pw[i+2]) - ord(pw[i+1]) == 1 and ord(pw[i+1]) - ord(pw[i]) == 1 for i in range(len(pw) - 2)):
        return False
    pairs = 0
    i = 0
    while i < len(pw) - 1:
        if pw[i] == pw[i+1]:
            pairs += 1
            i += 2
        else:
            i += 1
    return pairs >= 2

def next_password(pw):
    pw = increment(pw)
    while not valid(pw):
        pw = increment(pw)
    return pw

# space: O(1)
# time:  O(k) k = increments needed
def p1(data):
    return next_password(data)

# space: O(1)
# time:  O(k)
def p2(data):
    return next_password(next_password(data))

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
