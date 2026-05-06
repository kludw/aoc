# https://adventofcode.com/2020/day/22
require 'set'

def parse(data)
  data.split("\n\n").map { |b| b.lines[1..].map(&:to_i) }
end

def score(deck)
  deck.reverse.each_with_index.sum { |c, i| c * (i + 1) }
end

# space: O(n)
# time:  O(n^2)
def p1(data)
  d1, d2 = parse(data)
  while !d1.empty? && !d2.empty?
    a = d1.shift; b = d2.shift
    if a > b
      d1.push(a, b)
    else
      d2.push(b, a)
    end
  end
  score(d1.empty? ? d2 : d1)
end

def play(d1, d2)
  seen = Set.new
  while !d1.empty? && !d2.empty?
    key = [d1.dup, d2.dup]
    return [1, d1] if seen.include?(key)
    seen << key
    a = d1.shift; b = d2.shift
    if d1.length >= a && d2.length >= b
      sub_winner, _ = play(d1[0, a].dup, d2[0, b].dup)
    else
      sub_winner = a > b ? 1 : 2
    end
    if sub_winner == 1
      d1.push(a, b)
    else
      d2.push(b, a)
    end
  end
  d1.empty? ? [2, d2] : [1, d1]
end

# space: O(n^2)
# time:  O(n^2)
def p2(data)
  d1, d2 = parse(data)
  _, winner = play(d1, d2)
  score(winner)
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
