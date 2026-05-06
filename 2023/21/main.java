// https://adventofcode.com/2023/day/21
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static char[][] g;
    static int R, C;
    static int sr, sc;

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length; C = lines[0].length();
        g = new char[R][];
        for (int i = 0; i < R; i++) {
            g[i] = lines[i].toCharArray();
            int p = lines[i].indexOf('S');
            if (p >= 0) { sr = i; sc = p; }
        }
    }

    static int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};

    // Count reachable on infinite grid (with wrapping) in exactly N steps.
    static long bfsInfinite(int steps) {
        Set<Long> cur = new HashSet<>();
        cur.add((long) sr * 100000L + sc + 50000000000L); // arbitrary encoding
        // Use pair (r, c) as Long: r * BIG + c, with offset
        cur.clear();
        // Use HashSet of (r, c) pairs; encode (r + 1000000) * 2000000 + (c + 1000000).
        cur.add(encode(sr, sc));
        for (int s = 0; s < steps; s++) {
            Set<Long> next = new HashSet<>();
            for (long p : cur) {
                int[] xy = decode(p);
                for (int d = 0; d < 4; d++) {
                    int nr = xy[0] + dr[d], nc = xy[1] + dc[d];
                    int mr = ((nr % R) + R) % R, mc = ((nc % C) + C) % C;
                    if (g[mr][mc] == '#') continue;
                    next.add(encode(nr, nc));
                }
            }
            cur = next;
        }
        return cur.size();
    }

    static long encode(int r, int c) {
        return ((long)(r + 5_000_000)) * 10_000_000L + (c + 5_000_000);
    }
    static int[] decode(long p) {
        int c = (int)(p % 10_000_000L) - 5_000_000;
        int r = (int)(p / 10_000_000L) - 5_000_000;
        return new int[]{r, c};
    }

    // Count reachable in N steps on bounded grid.
    static long bfsBounded(int steps) {
        Set<Long> cur = new HashSet<>();
        cur.add(encode(sr, sc));
        for (int s = 0; s < steps; s++) {
            Set<Long> next = new HashSet<>();
            for (long p : cur) {
                int[] xy = decode(p);
                for (int d = 0; d < 4; d++) {
                    int nr = xy[0] + dr[d], nc = xy[1] + dc[d];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                    if (g[nr][nc] == '#') continue;
                    next.add(encode(nr, nc));
                }
            }
            cur = next;
        }
        return cur.size();
    }

    // space: O(reachable)
    // time:  O(steps * reachable)
    static long p1(String data) {
        parse(data);
        return bfsBounded(64);
    }

    // space: O(reachable)
    // time:  O(steps * reachable)
    static long p2(String data) {
        parse(data);
        // 26501365 = 65 + 131 * 202300 (where R = C = 131, sr = sc = 65)
        long N = 26501365L;
        long size = R; // assume R == C
        long rem = N % size; // should be 65
        long quotient = N / size; // 202300
        // Sample at rem, rem + size, rem + 2*size
        long y0 = bfsInfinite((int)rem);
        long y1 = bfsInfinite((int)(rem + size));
        long y2 = bfsInfinite((int)(rem + 2 * size));
        // Fit f(n) = a*n^2 + b*n + c where n = quotient (we want f at n).
        // At n=0: c = y0. At n=1: a + b + c = y1. At n=2: 4a + 2b + c = y2.
        long c = y0;
        long a = (y2 - 2 * y1 + y0) / 2;
        long b = y1 - y0 - a;
        long n = quotient;
        return a * n * n + b * n + c;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
