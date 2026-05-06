// https://adventofcode.com/2023/day/19
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static class Rule {
        int idx; // -1 means no condition (default)
        char op;
        int val;
        String dest;
    }

    static Map<String, List<Rule>> workflows;
    static List<int[]> parts;

    static int idxOf(char c) {
        switch (c) { case 'x': return 0; case 'm': return 1; case 'a': return 2; case 's': return 3; }
        return -1;
    }

    static void parse(String data) {
        workflows = new HashMap<>();
        parts = new ArrayList<>();
        String[] sections = data.split("\n\n");
        for (String line : sections[0].split("\n")) {
            int b = line.indexOf('{');
            String name = line.substring(0, b);
            String body = line.substring(b + 1, line.length() - 1);
            List<Rule> rules = new ArrayList<>();
            for (String r : body.split(",")) {
                Rule rule = new Rule();
                int colon = r.indexOf(':');
                if (colon < 0) {
                    rule.idx = -1;
                    rule.dest = r;
                } else {
                    rule.idx = idxOf(r.charAt(0));
                    rule.op = r.charAt(1);
                    rule.val = Integer.parseInt(r.substring(2, colon));
                    rule.dest = r.substring(colon + 1);
                }
                rules.add(rule);
            }
            workflows.put(name, rules);
        }
        for (String line : sections[1].split("\n")) {
            String body = line.substring(1, line.length() - 1);
            int[] p = new int[4];
            for (String kv : body.split(",")) {
                int i = idxOf(kv.charAt(0));
                p[i] = Integer.parseInt(kv.substring(2));
            }
            parts.add(p);
        }
    }

    static boolean accept(int[] p) {
        String name = "in";
        while (true) {
            if (name.equals("A")) return true;
            if (name.equals("R")) return false;
            for (Rule r : workflows.get(name)) {
                if (r.idx == -1) { name = r.dest; break; }
                int v = p[r.idx];
                if (r.op == '<' ? v < r.val : v > r.val) { name = r.dest; break; }
            }
        }
    }

    // space: O(N)
    // time:  O(N*W)
    static long p1(String data) {
        parse(data);
        long sum = 0;
        for (int[] p : parts) if (accept(p)) for (int v : p) sum += v;
        return sum;
    }

    // Recursively count accepted ranges. ranges = {x_lo, x_hi, m_lo, m_hi, a_lo, a_hi, s_lo, s_hi} all inclusive.
    static long countRanges(String name, int[] ranges) {
        if (name.equals("R")) return 0;
        for (int i = 0; i < 4; i++) if (ranges[i*2] > ranges[i*2+1]) return 0;
        if (name.equals("A")) {
            long prod = 1;
            for (int i = 0; i < 4; i++) prod *= (ranges[i*2+1] - ranges[i*2] + 1);
            return prod;
        }
        long total = 0;
        int[] cur = ranges.clone();
        for (Rule r : workflows.get(name)) {
            if (r.idx == -1) {
                total += countRanges(r.dest, cur);
                break;
            }
            int lo = cur[r.idx * 2], hi = cur[r.idx * 2 + 1];
            int matchLo, matchHi, restLo, restHi;
            if (r.op == '<') {
                // lo..min(hi, val-1) matches; rest is max(lo, val)..hi
                matchLo = lo; matchHi = Math.min(hi, r.val - 1);
                restLo = Math.max(lo, r.val); restHi = hi;
            } else {
                matchLo = Math.max(lo, r.val + 1); matchHi = hi;
                restLo = lo; restHi = Math.min(hi, r.val);
            }
            if (matchLo <= matchHi) {
                int[] next = cur.clone();
                next[r.idx * 2] = matchLo; next[r.idx * 2 + 1] = matchHi;
                total += countRanges(r.dest, next);
            }
            if (restLo > restHi) return total;
            cur[r.idx * 2] = restLo; cur[r.idx * 2 + 1] = restHi;
        }
        return total;
    }

    // space: O(W)
    // time:  O(W * 4 splits per rule)
    static long p2(String data) {
        parse(data);
        return countRanges("in", new int[]{1, 4000, 1, 4000, 1, 4000, 1, 4000});
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
