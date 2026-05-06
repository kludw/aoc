// https://adventofcode.com/2023/day/12
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static String pat;
    static int[] groups;
    static long[][][] memo;

    static long count(int i, int g, int k) {
        if (i == pat.length()) {
            if (g == groups.length && k == 0) return 1;
            if (g == groups.length - 1 && k == groups[g]) return 1;
            return 0;
        }
        if (memo[i][g][k] != -1) return memo[i][g][k];
        long total = 0;
        for (char c : new char[]{'.', '#'}) {
            char actual = pat.charAt(i);
            if (actual != '?' && actual != c) continue;
            if (c == '.') {
                if (k == 0) total += count(i + 1, g, 0);
                else if (g < groups.length && k == groups[g]) total += count(i + 1, g + 1, 0);
            } else {
                if (g < groups.length && k + 1 <= groups[g]) total += count(i + 1, g, k + 1);
            }
        }
        return memo[i][g][k] = total;
    }

    static long countLine(String line) {
        String[] parts = line.split(" ");
        pat = parts[0];
        String[] gs = parts[1].split(",");
        groups = new int[gs.length];
        for (int i = 0; i < gs.length; i++) groups[i] = Integer.parseInt(gs[i]);
        int maxK = 0;
        for (int v : groups) maxK = Math.max(maxK, v);
        memo = new long[pat.length() + 1][groups.length + 1][maxK + 2];
        for (long[][] a : memo) for (long[] b : a) Arrays.fill(b, -1);
        return count(0, 0, 0);
    }

    // space: O(L * G * K)
    // time:  O(N * L * G * K)
    static long p1(String data) {
        long total = 0;
        for (String line : data.split("\n")) total += countLine(line);
        return total;
    }

    // space: O(5L * 5G * K)
    // time:  O(N * 5L * 5G * K)
    static long p2(String data) {
        long total = 0;
        for (String line : data.split("\n")) {
            String[] parts = line.split(" ");
            StringBuilder sb = new StringBuilder(parts[0]);
            StringBuilder sg = new StringBuilder(parts[1]);
            for (int i = 0; i < 4; i++) {
                sb.append('?').append(parts[0]);
                sg.append(',').append(parts[1]);
            }
            total += countLine(sb.toString() + " " + sg.toString());
        }
        return total;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
