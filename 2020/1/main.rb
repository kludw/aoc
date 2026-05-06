# https://adventofcode.com/2020/day/1
require 'set'

# space: O(n)
# time:  O(n)
def p1(data)
  nums = data.lines.map(&:to_i)
  seen = Set.new
  nums.each do |n|
    return n * (2020 - n) if seen.include?(2020 - n)
    seen << n
  end
end

# space: O(n)
# time:  O(n^2)
def p2(data)
  nums = data.lines.map(&:to_i)
  set = nums.to_set
  nums.each_with_index do |a, i|
    nums[i+1..].each do |b|
      c = 2020 - a - b
      return a * b * c if set.include?(c)
    end
  end
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
