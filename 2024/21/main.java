// https://adventofcode.com/2024/day/21
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int[] keyPos(char c, boolean numeric) {
        if (numeric) {
            switch (c) {
                case '7': return new int[]{0, 0}; case '8': return new int[]{0, 1}; case '9': return new int[]{0, 2};
                case '4': return new int[]{1, 0}; case '5': return new int[]{1, 1}; case '6': return new int[]{1, 2};
                case '1': return new int[]{2, 0}; case '2': return new int[]{2, 1}; case '3': return new int[]{2, 2};
                case '0': return new int[]{3, 1}; case 'A': return new int[]{3, 2};
            }
        } else {
            switch (c) {
                case '^': return new int[]{0, 1}; case 'A': return new int[]{0, 2};
                case '<': return new int[]{1, 0}; case 'v': return new int[]{1, 1}; case '>': return new int[]{1, 2};
            }
        }
        return null;
    }

    static int[] gap(boolean numeric) { return numeric ? new int[]{3, 0} : new int[]{0, 0}; }

    static List<String> pathsBetween(char from, char to, boolean numeric) {
        int[] f = keyPos(from, numeric), t = keyPos(to, numeric), gp = gap(numeric);
        int dr = t[0] - f[0], dc = t[1] - f[1];
        StringBuilder horiz = new StringBuilder(), vert = new StringBuilder();
        for (int i = 0; i < Math.abs(dc); i++) horiz.append(dc > 0 ? '>' : '<');
        for (int i = 0; i < Math.abs(dr); i++) vert.append(dr > 0 ? 'v' : '^');
        List<String> out = new ArrayList<>();
        // option 1: horizontal first → corner (f[0], t[1])
        if (!(f[0] == gp[0] && t[1] == gp[1])) out.add(horiz.toString() + vert.toString() + "A");
        // option 2: vertical first → corner (t[0], f[1])
        if (!(t[0] == gp[0] && f[1] == gp[1])) out.add(vert.toString() + horiz.toString() + "A");
        if (out.size() == 2 && out.get(0).equals(out.get(1))) out.remove(1);
        return out;
    }

    static Map<String, Long> memo = new HashMap<>();

    // Cost in human keystrokes to make a robot at this layer move from `from` to `to` and press A.
    // numeric: whether this layer's keypad is the numeric keypad.
    // depth: number of additional directional layers above this layer (depth=0 means we directly type on this keypad).
    static long cost(char from, char to, int depth, boolean numeric) {
        if (depth == 0) return 1; // we press one button to "do this action" — wait this isn't quite right.
        String key = "" + from + to + depth + (numeric ? '#' : 'd');
        Long v = memo.get(key);
        if (v != null) return v;
        long best = Long.MAX_VALUE;
        for (String P : pathsBetween(from, to, numeric)) {
            long c = 0;
            char prev = 'A';
            for (char ch : P.toCharArray()) {
                c += cost(prev, ch, depth - 1, false);
                prev = ch;
            }
            best = Math.min(best, c);
        }
        memo.put(key, best);
        return best;
    }

    static long solve(String data, int directionalLayers) {
        memo.clear();
        long total = 0;
        for (String code : data.split("\n")) {
            long len = 0;
            char prev = 'A';
            for (char ch : code.toCharArray()) {
                len += cost(prev, ch, directionalLayers + 1, true);
                prev = ch;
            }
            int num = Integer.parseInt(code.substring(0, code.length() - 1));
            total += len * num;
        }
        return total;
    }

    // space: O(memo)
    // time:  O(memo)
    static long p1(String data) { return solve(data, 2); }

    // space: O(memo)
    // time:  O(memo)
    static long p2(String data) { return solve(data, 25); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
