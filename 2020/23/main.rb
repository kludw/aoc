# https://adventofcode.com/2020/day/23

def play(cups, moves)
  n = cups.length
  nxt = Array.new(n + 1)
  cups.each_with_index do |c, i|
    nxt[c] = cups[(i + 1) % n]
  end
  current = cups[0]
  moves.times do
    a = nxt[current]
    b = nxt[a]
    c = nxt[b]
    nxt[current] = nxt[c]
    dest = current - 1
    dest = n if dest < 1
    while [a, b, c].include?(dest)
      dest -= 1
      dest = n if dest < 1
    end
    nxt[c] = nxt[dest]
    nxt[dest] = a
    current = nxt[current]
  end
  nxt
end

# space: O(n)
# time:  O(moves)
def p1(data)
  cups = data.chars.map(&:to_i)
  nxt = play(cups, 100)
  result = []
  cur = nxt[1]
  while cur != 1
    result << cur
    cur = nxt[cur]
  end
  result.join
end

# space: O(N)
# time:  O(moves)
def p2(data)
  cups = data.chars.map(&:to_i)
  cups.concat(((cups.max + 1)..1_000_000).to_a)
  nxt = play(cups, 10_000_000)
  a = nxt[1]
  b = nxt[a]
  a * b
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
