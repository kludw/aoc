# https://adventofcode.com/2020/day/14

# space: O(addrs)
# time:  O(n)
def p1(data)
  mem = {}
  set_mask = 0
  clear_mask = 0
  data.lines.each do |line|
    line = line.chomp
    if line.start_with?('mask = ')
      mask = line[7..]
      set_mask = mask.tr('X', '0').to_i(2)
      clear_mask = mask.tr('X', '1').to_i(2)
    else
      m = line.match(/mem\[(\d+)\] = (\d+)/)
      addr, val = m[1].to_i, m[2].to_i
      mem[addr] = (val & clear_mask) | set_mask
    end
  end
  mem.values.sum
end

# space: O(addrs)
# time:  O(n * 2^X)
def p2(data)
  mem = {}
  mask = ''
  data.lines.each do |line|
    line = line.chomp
    if line.start_with?('mask = ')
      mask = line[7..]
    else
      m = line.match(/mem\[(\d+)\] = (\d+)/)
      addr, val = m[1].to_i, m[2].to_i
      bits = addr.to_s(2).rjust(36, '0')
      addr_chars = (0...36).map do |i|
        case mask[i]
        when '0' then bits[i]
        when '1' then '1'
        when 'X' then 'X'
        end
      end
      x_positions = (0...36).select { |i| addr_chars[i] == 'X' }
      (0...(1 << x_positions.length)).each do |combo|
        a = addr_chars.dup
        x_positions.each_with_index do |pos, i|
          a[pos] = ((combo >> i) & 1).to_s
        end
        mem[a.join.to_i(2)] = val
      end
    end
  end
  mem.values.sum
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
