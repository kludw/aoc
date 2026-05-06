# https://adventofcode.com/2020/day/13

# space: O(n)
# time:  O(n)
def p1(data)
  lines = data.lines
  earliest = lines[0].to_i
  buses = lines[1].split(',').reject { |x| x == 'x' }.map(&:to_i)
  bus, wait = buses.map { |b| [b, b - earliest % b] }.min_by { |_, w| w }
  bus * wait
end

# space: O(n)
# time:  O(n)
def p2(data)
  schedule = data.lines[1].split(',').each_with_index.reject { |b, _| b == 'x' }.map { |b, i| [b.to_i, i] }
  t = 0
  step = 1
  schedule.each do |bus, offset|
    t += step while (t + offset) % bus != 0
    step *= bus
  end
  t
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
