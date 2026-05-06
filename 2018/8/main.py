# https://adventofcode.com/2018/day/8

def parse_node(it):
    n_children = next(it)
    n_meta = next(it)
    children = [parse_node(it) for _ in range(n_children)]
    meta = [next(it) for _ in range(n_meta)]
    return children, meta

def metasum(node):
    children, meta = node
    return sum(meta) + sum(metasum(c) for c in children)

def value(node):
    children, meta = node
    if not children:
        return sum(meta)
    return sum(value(children[i-1]) for i in meta if 1 <= i <= len(children))

# space: O(n)
# time:  O(n)
def p1(data):
    return metasum(parse_node(iter(int(x) for x in data.split())))

# space: O(n)
# time:  O(n)
def p2(data):
    return value(parse_node(iter(int(x) for x in data.split())))

if __name__ == '__main__':
    with open('input.txt') as f:
        data = f.read().strip()

    print(f'1: {p1(data)}')
    print(f'2: {p2(data)}')
