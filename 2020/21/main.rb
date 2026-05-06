# https://adventofcode.com/2020/day/21
require 'set'

def parse(data)
  data.lines.map do |line|
    m = line.match(/(.+) \(contains (.+)\)/)
    [m[1].split.to_set, m[2].split(', ')]
  end
end

def deduce(foods)
  candidates = {}
  foods.each do |ingr, allergens|
    allergens.each do |a|
      if candidates[a]
        candidates[a] = candidates[a] & ingr
      else
        candidates[a] = ingr.dup
      end
    end
  end
  candidates
end

# space: O(n)
# time:  O(n^2)
def p1(data)
  foods = parse(data)
  candidates = deduce(foods)
  possibly_allergic = candidates.values.reduce(Set.new, :|)
  foods.sum { |ingr, _| (ingr - possibly_allergic).size }
end

# space: O(n)
# time:  O(n^2)
def p2(data)
  foods = parse(data)
  candidates = deduce(foods)
  resolved = {}
  while resolved.size < candidates.size
    candidates.each do |a, c|
      next if resolved.key?(a)
      remaining = c - resolved.values.to_set
      if remaining.size == 1
        resolved[a] = remaining.first
      end
    end
  end
  resolved.sort.map { |_, ing| ing }.join(',')
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
