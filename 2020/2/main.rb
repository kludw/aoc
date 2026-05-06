# https://adventofcode.com/2020/day/2

def parse(line)
  m = line.match(/(\d+)-(\d+) (\w): (\w+)/)
  [m[1].to_i, m[2].to_i, m[3], m[4]]
end

# space: O(1)
# time:  O(n)
def p1(data)
  data.lines.count do |line|
    a, b, c, pw = parse(line)
    n = pw.count(c)
    n >= a && n <= b
  end
end

# space: O(1)
# time:  O(n)
def p2(data)
  data.lines.count do |line|
    a, b, c, pw = parse(line)
    (pw[a-1] == c) ^ (pw[b-1] == c)
  end
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
