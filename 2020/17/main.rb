# https://adventofcode.com/2020/day/17
require 'set'

def neighbors(point)
  dims = point.length
  diffs = [-1, 0, 1].repeated_permutation(dims).to_a - [[0] * dims]
  diffs.map { |d| (0...dims).map { |i| point[i] + d[i] } }
end

def step(active)
  candidates = Hash.new(0)
  active.each do |p|
    neighbors(p).each { |n| candidates[n] += 1 }
  end
  new_active = Set.new
  candidates.each do |p, count|
    if active.include?(p)
      new_active << p if [2, 3].include?(count)
    else
      new_active << p if count == 3
    end
  end
  new_active
end

def parse(data, dims)
  active = Set.new
  data.lines.each_with_index do |line, y|
    line.chomp.chars.each_with_index do |ch, x|
      if ch == '#'
        point = [x, y] + [0] * (dims - 2)
        active << point
      end
    end
  end
  active
end

# space: O(active^d)
# time:  O(6 * active^d)
def p1(data)
  active = parse(data, 3)
  6.times { active = step(active) }
  active.size
end

# space: O(active^d)
# time:  O(6 * active^d)
def p2(data)
  active = parse(data, 4)
  6.times { active = step(active) }
  active.size
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
