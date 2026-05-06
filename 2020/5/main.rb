# https://adventofcode.com/2020/day/5

def seat_id(line)
  line.tr('FBLR', '0101').to_i(2)
end

# space: O(n)
# time:  O(n)
def p1(data)
  data.lines.map { |l| seat_id(l.chomp) }.max
end

# space: O(n)
# time:  O(n log n)
def p2(data)
  ids = data.lines.map { |l| seat_id(l.chomp) }.sort
  ids.each_cons(2) { |a, b| return a + 1 if b - a == 2 }
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
