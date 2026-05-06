// https://adventofcode.com/2024/day/17
import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class Solution {
    static long A, B, C;
    static int[] program;

    static void parse(String data) {
        Matcher m = Pattern.compile("Register A: (\\d+)").matcher(data); m.find(); A = Long.parseLong(m.group(1));
        m = Pattern.compile("Register B: (\\d+)").matcher(data); m.find(); B = Long.parseLong(m.group(1));
        m = Pattern.compile("Register C: (\\d+)").matcher(data); m.find(); C = Long.parseLong(m.group(1));
        m = Pattern.compile("Program: ([\\d,]+)").matcher(data); m.find();
        String[] parts = m.group(1).split(",");
        program = new int[parts.length];
        for (int i = 0; i < parts.length; i++) program[i] = Integer.parseInt(parts[i]);
    }

    static List<Integer> run(long initialA) {
        long a = initialA, b = 0, c = 0;
        List<Integer> out = new ArrayList<>();
        int ip = 0;
        while (ip < program.length) {
            int op = program[ip], arg = program[ip + 1];
            long combo;
            switch (arg) {
                case 0: case 1: case 2: case 3: combo = arg; break;
                case 4: combo = a; break;
                case 5: combo = b; break;
                case 6: combo = c; break;
                default: combo = 0;
            }
            switch (op) {
                case 0: a >>>= combo; break;
                case 1: b ^= arg; break;
                case 2: b = combo & 7; break;
                case 3: if (a != 0) { ip = arg; continue; } break;
                case 4: b ^= c; break;
                case 5: out.add((int) (combo & 7)); break;
                case 6: b = a >>> combo; break;
                case 7: c = a >>> combo; break;
            }
            ip += 2;
        }
        return out;
    }

    static String runPrint(long initialA) {
        List<Integer> out = run(initialA);
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < out.size(); i++) {
            if (i > 0) sb.append(',');
            sb.append(out.get(i));
        }
        return sb.toString();
    }

    // Search for A by working from MSB down. After each match, recurse with one more output digit.
    static long search(long candidate, int idx) {
        if (idx < 0) return candidate;
        for (int d = 0; d < 8; d++) {
            long newA = (candidate << 3) | d;
            List<Integer> out = run(newA);
            if (out.size() > program.length - idx) continue;
            // Check that out matches program[idx..]
            boolean ok = true;
            for (int i = 0; i < out.size(); i++) {
                if (out.get(i) != program[idx + i]) { ok = false; break; }
            }
            if (!ok) continue;
            if (idx == 0) {
                if (out.size() == program.length) return newA;
                continue;
            }
            long r = search(newA, idx - 1);
            if (r != -1) return r;
        }
        return -1;
    }

    static long p2val;

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        parse(data);
        System.out.println("1: " + runPrint(A));
        long r = search(0, program.length - 1);
        System.out.println("2: " + r);
    }
}
