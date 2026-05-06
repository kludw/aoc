# https://adventofcode.com/2020/day/16

def parse(data)
  blocks = data.split("\n\n")
  rules = {}
  blocks[0].lines.each do |line|
    m = line.match(/(.+): (\d+)-(\d+) or (\d+)-(\d+)/)
    rules[m[1]] = [(m[2].to_i..m[3].to_i), (m[4].to_i..m[5].to_i)]
  end
  my = blocks[1].lines[1].split(',').map(&:to_i)
  nearby = blocks[2].lines[1..].map { |l| l.split(',').map(&:to_i) }
  [rules, my, nearby]
end

def matches_any?(rules, val)
  rules.any? { |_, ranges| ranges.any? { |r| r.cover?(val) } }
end

# space: O(n)
# time:  O(n * rules)
def p1(data)
  rules, _, nearby = parse(data)
  nearby.flatten.reject { |v| matches_any?(rules, v) }.sum
end

# space: O(n*f)
# time:  O(n * f^2)
def p2(data)
  rules, my, nearby = parse(data)
  valid = nearby.select { |t| t.all? { |v| matches_any?(rules, v) } }
  n = my.length
  candidates = (0...n).map { |i| rules.keys.select { |name| valid.all? { |t| rules[name].any? { |r| r.cover?(t[i]) } } } }
  assigned = {}
  while assigned.size < n
    (0...n).each do |i|
      next if assigned.key?(i)
      remaining = candidates[i] - assigned.values
      if remaining.length == 1
        assigned[i] = remaining[0]
      end
    end
  end
  assigned.select { |_, name| name.start_with?('departure') }.map { |i, _| my[i] }.reduce(:*)
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
