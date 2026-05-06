# https://adventofcode.com/2020/day/8
require 'set'

def run(prog)
  acc = 0
  ip = 0
  seen = Set.new
  while ip < prog.length
    return [false, acc] if seen.include?(ip)
    seen << ip
    op, arg = prog[ip]
    case op
    when 'acc' then acc += arg; ip += 1
    when 'jmp' then ip += arg
    when 'nop' then ip += 1
    end
  end
  [true, acc]
end

def parse(data)
  data.lines.map { |l| op, n = l.split; [op, n.to_i] }
end

# space: O(n)
# time:  O(n)
def p1(data)
  run(parse(data))[1]
end

# space: O(n)
# time:  O(n^2)
def p2(data)
  prog = parse(data)
  prog.each_with_index do |(op, _), i|
    next unless %w[jmp nop].include?(op)
    swapped = prog.map(&:dup)
    swapped[i][0] = op == 'jmp' ? 'nop' : 'jmp'
    ok, acc = run(swapped)
    return acc if ok
  end
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
