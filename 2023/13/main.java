// https://adventofcode.com/2023/day/13
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    // For each potential row reflection above row r (0-indexed, between rows r-1 and r), count mismatches.
    static int rowReflectionMismatches(char[][] g, int r) {
        int R = g.length, C = g[0].length;
        int mismatches = 0;
        for (int d = 0; d < Math.min(r, R - r); d++) {
            int up = r - 1 - d, dn = r + d;
            for (int c = 0; c < C; c++) if (g[up][c] != g[dn][c]) mismatches++;
        }
        return mismatches;
    }

    static int colReflectionMismatches(char[][] g, int c) {
        int R = g.length, C = g[0].length;
        int mismatches = 0;
        for (int d = 0; d < Math.min(c, C - c); d++) {
            int lt = c - 1 - d, rt = c + d;
            for (int r = 0; r < R; r++) if (g[r][lt] != g[r][rt]) mismatches++;
        }
        return mismatches;
    }

    static long score(char[][] g, int targetMismatches) {
        int R = g.length, C = g[0].length;
        for (int r = 1; r < R; r++) if (rowReflectionMismatches(g, r) == targetMismatches) return 100L * r;
        for (int c = 1; c < C; c++) if (colReflectionMismatches(g, c) == targetMismatches) return c;
        return 0;
    }

    static long solve(String data, int targetMismatches) {
        long total = 0;
        for (String section : data.split("\n\n")) {
            String[] lines = section.split("\n");
            char[][] g = new char[lines.length][];
            for (int i = 0; i < lines.length; i++) g[i] = lines[i].toCharArray();
            total += score(g, targetMismatches);
        }
        return total;
    }

    // space: O(R*C)
    // time:  O(N*R*C*max(R,C))
    static long p1(String data) { return solve(data, 0); }

    // space: O(R*C)
    // time:  O(N*R*C*max(R,C))
    static long p2(String data) { return solve(data, 1); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
