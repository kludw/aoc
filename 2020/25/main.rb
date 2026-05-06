# https://adventofcode.com/2020/day/25

MOD = 20201227

def find_loop(pubkey)
  v = 1
  loops = 0
  while v != pubkey
    v = (v * 7) % MOD
    loops += 1
  end
  loops
end

# space: O(1)
# time:  O(loop_size)
def p1(data)
  card_pub, door_pub = data.lines.map(&:to_i)
  card_loop = find_loop(card_pub)
  v = 1
  card_loop.times { v = (v * door_pub) % MOD }
  v
end

def p2(data); nil; end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
