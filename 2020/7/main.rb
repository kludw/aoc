# https://adventofcode.com/2020/day/7

def parse(data)
  rules = {}
  data.lines.each do |line|
    line = line.chomp
    outer, inner = line.split(' bags contain ')
    rules[outer] = []
    next if inner.start_with?('no other')
    inner.split(', ').each do |part|
      m = part.match(/(\d+) (.+?) bags?/)
      rules[outer] << [m[1].to_i, m[2]]
    end
  end
  rules
end

# space: O(n)
# time:  O(n^2)
def p1(data)
  rules = parse(data)
  cache = {}
  contains = nil
  contains = lambda do |bag|
    return cache[bag] if cache.key?(bag)
    cache[bag] = rules[bag].any? { |_, b| b == 'shiny gold' || contains.call(b) }
  end
  rules.keys.count { |b| contains.call(b) }
end

# space: O(n)
# time:  O(n)
def p2(data)
  rules = parse(data)
  cache = {}
  count = nil
  count = lambda do |bag|
    return cache[bag] if cache.key?(bag)
    cache[bag] = rules[bag].sum { |n, b| n + n * count.call(b) }
  end
  count.call('shiny gold')
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
