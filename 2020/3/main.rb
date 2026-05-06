# https://adventofcode.com/2020/day/3

def trees(grid, dx, dy)
  w = grid[0].length
  count = 0
  y = 0
  x = 0
  while y < grid.length
    count += 1 if grid[y][x % w] == '#'
    x += dx
    y += dy
  end
  count
end

# space: O(grid)
# time:  O(rows)
def p1(data)
  grid = data.lines.map(&:chomp)
  trees(grid, 3, 1)
end

# space: O(grid)
# time:  O(rows)
def p2(data)
  grid = data.lines.map(&:chomp)
  [[1,1],[3,1],[5,1],[7,1],[1,2]].map { |dx, dy| trees(grid, dx, dy) }.reduce(:*)
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
