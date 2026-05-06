# https://adventofcode.com/2020/day/19

def parse(data)
  rules_text, messages_text = data.split("\n\n")
  rules = {}
  rules_text.lines.each do |line|
    id, rest = line.chomp.split(': ', 2)
    if rest.start_with?('"')
      rules[id.to_i] = rest[1]
    else
      rules[id.to_i] = rest.split(' | ').map { |alt| alt.split.map(&:to_i) }
    end
  end
  [rules, messages_text.lines.map(&:chomp)]
end

# Returns array of possible remaining strings after matching rule
def match(rules, rule, s)
  if rules[rule].is_a?(String)
    return s.length >= 1 && s[0] == rules[rule] ? [s[1..]] : []
  end
  rules[rule].flat_map do |alt|
    states = [s]
    alt.each do |sub|
      states = states.flat_map { |st| match(rules, sub, st) }
      break if states.empty?
    end
    states
  end
end

def matches?(rules, message)
  match(rules, 0, message).any? { |rem| rem.empty? }
end

# space: O(rules)
# time:  O(messages * rules)
def p1(data)
  rules, messages = parse(data)
  messages.count { |m| matches?(rules, m) }
end

# space: O(rules)
# time:  O(messages * rules)
def p2(data)
  rules, messages = parse(data)
  rules[8] = [[42], [42, 8]]
  rules[11] = [[42, 31], [42, 11, 31]]
  messages.count { |m| matches?(rules, m) }
end

if __FILE__ == $0
  data = File.read('input.txt').strip
  puts "1: #{p1(data)}"
  puts "2: #{p2(data)}"
end
