# https://adventofcode.com/2020/day/10

# space: O(n)
# time:  O(n log n)
def p1(data)
  nums = [0, *data.lines.map(&:to_i).sort]
  nums << nums.last + 3
  diffs = nums.each_cons(2).map { |a, b| b - a }
  diffs.count(1) * diffs.count(3)
end

# space: O(n)
# time:  O(n)
def p2(data)
  nums = [0, *data.lines.map(&:to_i).sort]
  nums << nums.last + 3
  ways = { 0 => 1 }
  nums[1..].each do |n|
    ways[n] = (ways[n-1] || 0) + (ways[n-2] || 0) + (ways[n-3] || 0)
  end
  ways[nums.last]
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
