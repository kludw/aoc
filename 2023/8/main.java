// https://adventofcode.com/2023/day/8
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static String instructions;
    static Map<String, String[]> nodes;

    static void parse(String data) {
        String[] parts = data.split("\n\n");
        instructions = parts[0];
        nodes = new HashMap<>();
        for (String line : parts[1].split("\n")) {
            String name = line.substring(0, 3);
            String left = line.substring(7, 10);
            String right = line.substring(12, 15);
            nodes.put(name, new String[]{left, right});
        }
    }

    static long stepsUntil(String start, java.util.function.Predicate<String> isEnd) {
        String cur = start;
        long steps = 0;
        int n = instructions.length();
        while (!isEnd.test(cur)) {
            char c = instructions.charAt((int) (steps % n));
            cur = nodes.get(cur)[c == 'L' ? 0 : 1];
            steps++;
        }
        return steps;
    }

    static long gcd(long a, long b) { while (b != 0) { long t = a % b; a = b; b = t; } return a; }

    // space: O(N)
    // time:  O(steps)
    static long p1(String data) {
        parse(data);
        return stepsUntil("AAA", s -> s.equals("ZZZ"));
    }

    // space: O(N)
    // time:  O(N * steps)
    static long p2(String data) {
        parse(data);
        long lcm = 1;
        for (String s : nodes.keySet()) {
            if (s.endsWith("A")) {
                long c = stepsUntil(s, x -> x.endsWith("Z"));
                lcm = lcm / gcd(lcm, c) * c;
            }
        }
        return lcm;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
