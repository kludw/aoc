# https://adventofcode.com/2018/day/5

def react(s):
    stack = []
    for c in s:
        if stack and stack[-1] != c and stack[-1].lower() == c.lower():
            stack.pop()
        else:
            stack.append(c)
    return len(stack)

# space: O(n)
# time:  O(n)
def p1(data):
    return react(data)

# space: O(n)
# time:  O(26 * n)
def p2(data):
    return min(react(data.replace(c, '').replace(c.upper(), '')) for c in 'abcdefghijklmnopqrstuvwxyz')

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
