# https://adventofcode.com/2020/day/20

def parse(data)
  tiles = {}
  data.split("\n\n").each do |block|
    lines = block.lines
    id = lines[0].match(/\d+/)[0].to_i
    tiles[id] = lines[1..].map(&:chomp)
  end
  tiles
end

def edges(tile)
  [
    tile[0],
    tile[-1],
    tile.map { |row| row[0] }.join,
    tile.map { |row| row[-1] }.join,
  ]
end

def all_edges(tile)
  edges(tile) + edges(tile).map(&:reverse)
end

# space: O(n)
# time:  O(n^2)
def p1(data)
  tiles = parse(data)
  matches = Hash.new(0)
  ids = tiles.keys
  ids.each_with_index do |a, i|
    edges_a = all_edges(tiles[a])
    ids[i+1..].each do |b|
      edges_b = edges(tiles[b])
      shared = (edges_a & edges_b).any?
      if shared
        matches[a] += 1
        matches[b] += 1
      end
    end
  end
  matches.select { |_, c| c == 2 }.keys.reduce(:*)
end

def rotate(tile)
  n = tile.length
  (0...n).map { |r| (0...n).map { |c| tile[n - 1 - c][r] }.join }
end

def flip(tile)
  tile.map(&:reverse)
end

def all_orientations(tile)
  result = []
  cur = tile
  4.times do
    result << cur
    result << flip(cur)
    cur = rotate(cur)
  end
  result
end

# space: O(n^2)
# time:  O(n^2)
def p2(data)
  tiles = parse(data)
  ids = tiles.keys
  size = Math.sqrt(ids.length).to_i
  neighbors = Hash.new { |h, k| h[k] = [] }
  ids.each_with_index do |a, i|
    edges_a = all_edges(tiles[a])
    ids[i+1..].each do |b|
      if (edges_a & edges(tiles[b])).any?
        neighbors[a] << b
        neighbors[b] << a
      end
    end
  end
  corners = neighbors.select { |_, n| n.length == 2 }.keys

  grid = Array.new(size) { Array.new(size) }
  used = {}
  first = corners[0]
  first_neighbors = neighbors[first]
  all_orientations(tiles[first]).each do |orient|
    e = edges(orient)
    top_match = first_neighbors.any? { |n| (all_edges(tiles[n]).include?(e[0])) }
    left_match = first_neighbors.any? { |n| (all_edges(tiles[n]).include?(e[2])) }
    if !top_match && !left_match
      grid[0][0] = orient
      used[first] = true
      break
    end
  end

  size.times do |y|
    size.times do |x|
      next if x == 0 && y == 0
      need_left = x > 0 ? grid[y][x-1].map { |row| row[-1] }.join : nil
      need_top = y > 0 ? grid[y-1][x][-1] : nil
      ids.each do |id|
        next if used[id]
        found = false
        all_orientations(tiles[id]).each do |orient|
          left_match = need_left.nil? || orient.map { |row| row[0] }.join == need_left
          top_match = need_top.nil? || orient[0] == need_top
          if left_match && top_match
            grid[y][x] = orient
            used[id] = true
            found = true
            break
          end
        end
        break if found
      end
    end
  end

  tile_size = grid[0][0].length
  inner = tile_size - 2
  full = []
  size.times do |y|
    inner.times do |r|
      row = ''
      size.times do |x|
        row += grid[y][x][r + 1][1...-1]
      end
      full << row
    end
  end

  monster = [
    "                  # ",
    "#    ##    ##    ###",
    " #  #  #  #  #  #   ",
  ]
  monster_offsets = []
  monster.each_with_index do |line, dy|
    line.chars.each_with_index do |ch, dx|
      monster_offsets << [dx, dy] if ch == '#'
    end
  end
  mw = monster[0].length
  mh = monster.length

  all_orientations(full).each do |img|
    h = img.length
    w = img[0].length
    monster_count = 0
    (0..h - mh).each do |y|
      (0..w - mw).each do |x|
        if monster_offsets.all? { |dx, dy| img[y + dy][x + dx] == '#' }
          monster_count += 1
        end
      end
    end
    if monster_count > 0
      total_hash = img.sum { |r| r.count('#') }
      return total_hash - monster_count * monster_offsets.length
    end
  end
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
