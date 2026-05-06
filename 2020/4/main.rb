# https://adventofcode.com/2020/day/4

REQUIRED = %w[byr iyr eyr hgt hcl ecl pid]

def passports(data)
  data.split("\n\n").map do |block|
    block.split(/\s+/).map { |kv| kv.split(':') }.to_h
  end
end

# space: O(n)
# time:  O(n)
def p1(data)
  passports(data).count { |pp| REQUIRED.all? { |k| pp.key?(k) } }
end

def valid?(pp)
  return false unless REQUIRED.all? { |k| pp.key?(k) }
  return false unless pp['byr'].to_i.between?(1920, 2002)
  return false unless pp['iyr'].to_i.between?(2010, 2020)
  return false unless pp['eyr'].to_i.between?(2020, 2030)
  m = pp['hgt'].match(/^(\d+)(cm|in)$/)
  return false unless m
  return false if m[2] == 'cm' && !m[1].to_i.between?(150, 193)
  return false if m[2] == 'in' && !m[1].to_i.between?(59, 76)
  return false unless pp['hcl'].match?(/^#[0-9a-f]{6}$/)
  return false unless %w[amb blu brn gry grn hzl oth].include?(pp['ecl'])
  return false unless pp['pid'].match?(/^\d{9}$/)
  true
end

# space: O(n)
# time:  O(n)
def p2(data)
  passports(data).count { |pp| valid?(pp) }
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
