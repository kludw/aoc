# https://adventofcode.com/2020/day/9

def find_invalid(nums)
  (25...nums.length).each do |i|
    target = nums[i]
    window = nums[i-25...i]
    found = false
    window.each do |a|
      if window.include?(target - a) && (target - a) != a
        found = true
        break
      end
    end
    return target unless found
  end
end

# space: O(n)
# time:  O(n * 25)
def p1(data)
  find_invalid(data.lines.map(&:to_i))
end

# space: O(n)
# time:  O(n^2)
def p2(data)
  nums = data.lines.map(&:to_i)
  target = find_invalid(nums)
  (0...nums.length).each do |i|
    sum = 0
    (i...nums.length).each do |j|
      sum += nums[j]
      if sum == target && j > i
        slice = nums[i..j]
        return slice.min + slice.max
      end
      break if sum > target
    end
  end
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
