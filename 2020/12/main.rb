# https://adventofcode.com/2020/day/12

# space: O(1)
# time:  O(n)
def p1(data)
  x = y = 0
  dx = 1; dy = 0
  data.lines.each do |line|
    op = line[0]; n = line[1..].to_i
    case op
    when 'N' then y -= n
    when 'S' then y += n
    when 'E' then x += n
    when 'W' then x -= n
    when 'L'
      (n / 90).times { dx, dy = dy, -dx }
    when 'R'
      (n / 90).times { dx, dy = -dy, dx }
    when 'F'
      x += dx * n; y += dy * n
    end
  end
  x.abs + y.abs
end

# space: O(1)
# time:  O(n)
def p2(data)
  x = y = 0
  wx = 10; wy = -1
  data.lines.each do |line|
    op = line[0]; n = line[1..].to_i
    case op
    when 'N' then wy -= n
    when 'S' then wy += n
    when 'E' then wx += n
    when 'W' then wx -= n
    when 'L'
      (n / 90).times { wx, wy = wy, -wx }
    when 'R'
      (n / 90).times { wx, wy = -wy, wx }
    when 'F'
      x += wx * n; y += wy * n
    end
  end
  x.abs + y.abs
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
