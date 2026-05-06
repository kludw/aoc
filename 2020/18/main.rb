# https://adventofcode.com/2020/day/18

def tokenize(s)
  s.gsub(/[()]/, ' \0 ').split
end

def eval_p1(tokens, idx = 0)
  val, idx = parse_atom_p1(tokens, idx)
  while idx < tokens.length && tokens[idx] != ')'
    op = tokens[idx]
    idx += 1
    rhs, idx = parse_atom_p1(tokens, idx)
    val = (op == '+') ? val + rhs : val * rhs
  end
  [val, idx]
end

def parse_atom_p1(tokens, idx)
  if tokens[idx] == '('
    val, idx = eval_p1(tokens, idx + 1)
    [val, idx + 1]
  else
    [tokens[idx].to_i, idx + 1]
  end
end

def eval_p2(tokens, idx = 0)
  val, idx = parse_term_p2(tokens, idx)
  while idx < tokens.length && tokens[idx] == '*'
    idx += 1
    rhs, idx = parse_term_p2(tokens, idx)
    val *= rhs
  end
  [val, idx]
end

def parse_term_p2(tokens, idx)
  val, idx = parse_atom_p2(tokens, idx)
  while idx < tokens.length && tokens[idx] == '+'
    idx += 1
    rhs, idx = parse_atom_p2(tokens, idx)
    val += rhs
  end
  [val, idx]
end

def parse_atom_p2(tokens, idx)
  if tokens[idx] == '('
    val, idx = eval_p2(tokens, idx + 1)
    [val, idx + 1]
  else
    [tokens[idx].to_i, idx + 1]
  end
end

# space: O(n)
# time:  O(n)
def p1(data)
  data.lines.sum { |l| eval_p1(tokenize(l.chomp))[0] }
end

# space: O(n)
# time:  O(n)
def p2(data)
  data.lines.sum { |l| eval_p2(tokenize(l.chomp))[0] }
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
