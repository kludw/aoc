# https://adventofcode.com/2018/day/1

# space: O(1)
# time:  O(n)
def p1(data):
    return sum(int(x) for x in data.splitlines())

# space: O(s)
# time:  O(s)
def p2(data):
    nums = [int(x) for x in data.splitlines()]
    seen = {0}
    freq = 0
    while True:
        for n in nums:
            freq += n
            if freq in seen:
                return freq
            seen.add(freq)

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
