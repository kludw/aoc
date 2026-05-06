# https://adventofcode.com/2020/day/24
require 'set'

DIRS = {
  'e'  => [1, 0],
  'w'  => [-1, 0],
  'ne' => [1, -1],
  'nw' => [0, -1],
  'se' => [0, 1],
  'sw' => [-1, 1],
}

def parse_path(line)
  path = []
  i = 0
  while i < line.length
    if 'ns'.include?(line[i])
      path << line[i, 2]
      i += 2
    else
      path << line[i]
      i += 1
    end
  end
  path
end

def initial_blacks(data)
  blacks = Set.new
  data.lines.each do |line|
    x = y = 0
    parse_path(line.chomp).each do |d|
      dx, dy = DIRS[d]
      x += dx; y += dy
    end
    if blacks.include?([x, y])
      blacks.delete([x, y])
    else
      blacks << [x, y]
    end
  end
  blacks
end

# space: O(n)
# time:  O(n)
def p1(data)
  initial_blacks(data).size
end

def step(blacks)
  counts = Hash.new(0)
  blacks.each do |x, y|
    DIRS.each_value do |dx, dy|
      counts[[x + dx, y + dy]] += 1
    end
  end
  new_blacks = Set.new
  # Iterate over union of black tiles and tiles with at least one black neighbor
  positions = blacks | counts.keys.to_set
  positions.each do |pos|
    n = counts[pos] || 0
    if blacks.include?(pos)
      new_blacks << pos if n == 1 || n == 2
    else
      new_blacks << pos if n == 2
    end
  end
  new_blacks
end

# space: O(n)
# time:  O(days * n)
def p2(data)
  blacks = initial_blacks(data)
  100.times { blacks = step(blacks) }
  blacks.size
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
