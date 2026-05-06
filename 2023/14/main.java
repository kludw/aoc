// https://adventofcode.com/2023/day/14
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static char[][] parse(String data) {
        String[] lines = data.split("\n");
        char[][] g = new char[lines.length][];
        for (int i = 0; i < lines.length; i++) g[i] = lines[i].toCharArray();
        return g;
    }

    // Tilt north: each O moves up as far as possible.
    static void tiltN(char[][] g) {
        int R = g.length, C = g[0].length;
        for (int c = 0; c < C; c++) {
            int next = 0;
            for (int r = 0; r < R; r++) {
                if (g[r][c] == '#') next = r + 1;
                else if (g[r][c] == 'O') {
                    g[r][c] = '.';
                    g[next][c] = 'O';
                    next++;
                }
            }
        }
    }
    static void tiltS(char[][] g) {
        int R = g.length, C = g[0].length;
        for (int c = 0; c < C; c++) {
            int next = R - 1;
            for (int r = R - 1; r >= 0; r--) {
                if (g[r][c] == '#') next = r - 1;
                else if (g[r][c] == 'O') {
                    g[r][c] = '.';
                    g[next][c] = 'O';
                    next--;
                }
            }
        }
    }
    static void tiltW(char[][] g) {
        int R = g.length, C = g[0].length;
        for (int r = 0; r < R; r++) {
            int next = 0;
            for (int c = 0; c < C; c++) {
                if (g[r][c] == '#') next = c + 1;
                else if (g[r][c] == 'O') {
                    g[r][c] = '.';
                    g[r][next] = 'O';
                    next++;
                }
            }
        }
    }
    static void tiltE(char[][] g) {
        int R = g.length, C = g[0].length;
        for (int r = 0; r < R; r++) {
            int next = C - 1;
            for (int c = C - 1; c >= 0; c--) {
                if (g[r][c] == '#') next = c - 1;
                else if (g[r][c] == 'O') {
                    g[r][c] = '.';
                    g[r][next] = 'O';
                    next--;
                }
            }
        }
    }

    static long load(char[][] g) {
        int R = g.length, C = g[0].length;
        long total = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++)
            if (g[r][c] == 'O') total += R - r;
        return total;
    }

    // space: O(R*C)
    // time:  O(R*C)
    static long p1(String data) {
        char[][] g = parse(data);
        tiltN(g);
        return load(g);
    }

    static String key(char[][] g) {
        StringBuilder sb = new StringBuilder();
        for (char[] row : g) sb.append(row).append('\n');
        return sb.toString();
    }

    // space: O(states * R*C)
    // time:  O(cycles_until_repeat * R*C)
    static long p2(String data) {
        char[][] g = parse(data);
        long N = 1_000_000_000L;
        Map<String, Long> seen = new HashMap<>();
        for (long i = 0; i < N; i++) {
            String k = key(g);
            if (seen.containsKey(k)) {
                long cycle = i - seen.get(k);
                long remaining = (N - i) % cycle;
                for (long j = 0; j < remaining; j++) {
                    tiltN(g); tiltW(g); tiltS(g); tiltE(g);
                }
                return load(g);
            }
            seen.put(k, i);
            tiltN(g); tiltW(g); tiltS(g); tiltE(g);
        }
        return load(g);
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
