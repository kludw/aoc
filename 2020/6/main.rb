# https://adventofcode.com/2020/day/6
require 'set'

# space: O(n)
# time:  O(n)
def p1(data)
  data.split("\n\n").sum { |group| group.delete("\n").chars.uniq.length }
end

# space: O(n)
# time:  O(n)
def p2(data)
  data.split("\n\n").sum do |group|
    sets = group.lines.map { |l| l.chomp.chars.to_set }
    sets.reduce(:&).length
  end
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
