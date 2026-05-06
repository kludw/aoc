# https://adventofcode.com/2020/day/11

DIRS = [[-1,-1],[-1,0],[-1,1],[0,-1],[0,1],[1,-1],[1,0],[1,1]]

def step_p1(grid)
  h, w = grid.length, grid[0].length
  new_grid = grid.map(&:dup)
  changed = false
  h.times do |r|
    w.times do |c|
      cell = grid[r][c]
      next if cell == '.'
      occ = DIRS.count { |dr, dc| nr = r+dr; nc = c+dc; nr >= 0 && nr < h && nc >= 0 && nc < w && grid[nr][nc] == '#' }
      if cell == 'L' && occ == 0
        new_grid[r][c] = '#'; changed = true
      elsif cell == '#' && occ >= 4
        new_grid[r][c] = 'L'; changed = true
      end
    end
  end
  [new_grid, changed]
end

def step_p2(grid)
  h, w = grid.length, grid[0].length
  new_grid = grid.map(&:dup)
  changed = false
  h.times do |r|
    w.times do |c|
      cell = grid[r][c]
      next if cell == '.'
      occ = DIRS.count do |dr, dc|
        nr, nc = r + dr, c + dc
        while nr >= 0 && nr < h && nc >= 0 && nc < w && grid[nr][nc] == '.'
          nr += dr; nc += dc
        end
        nr >= 0 && nr < h && nc >= 0 && nc < w && grid[nr][nc] == '#'
      end
      if cell == 'L' && occ == 0
        new_grid[r][c] = '#'; changed = true
      elsif cell == '#' && occ >= 5
        new_grid[r][c] = 'L'; changed = true
      end
    end
  end
  [new_grid, changed]
end

def stabilize(grid, step_fn)
  loop do
    grid, changed = step_fn.call(grid)
    return grid unless changed
  end
end

# space: O(grid)
# time:  O(steps * grid)
def p1(data)
  grid = data.lines.map { |l| l.chomp.chars }
  result = stabilize(grid, method(:step_p1))
  result.flatten.count('#')
end

# space: O(grid)
# time:  O(steps * grid)
def p2(data)
  grid = data.lines.map { |l| l.chomp.chars }
  result = stabilize(grid, method(:step_p2))
  result.flatten.count('#')
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
