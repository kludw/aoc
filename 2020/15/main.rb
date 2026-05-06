# https://adventofcode.com/2020/day/15

def play(data, target)
  nums = data.split(',').map(&:to_i)
  last_seen = {}
  nums[..-2].each_with_index { |n, i| last_seen[n] = i + 1 }
  prev = nums.last
  ((nums.length + 1)..target).each do |turn|
    cur = last_seen[prev] ? (turn - 1) - last_seen[prev] : 0
    last_seen[prev] = turn - 1
    prev = cur
  end
  prev
end

# space: O(n)
# time:  O(n)
def p1(data)
  play(data, 2020)
end

# space: O(n)
# time:  O(n)
def p2(data)
  play(data, 30_000_000)
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
