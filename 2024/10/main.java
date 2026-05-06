// https://adventofcode.com/2024/day/10
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int[][] g;
    static int R, C;
    static int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length; C = lines[0].length();
        g = new int[R][C];
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) g[r][c] = lines[r].charAt(c) - '0';
    }

    // Returns count of distinct 9s reachable (Part 1) or # of paths (Part 2).
    static long countFrom(int sr, int sc, boolean countPaths) {
        if (countPaths) {
            // DFS sum
            return paths(sr, sc);
        } else {
            Set<Integer> nines = new HashSet<>();
            dfs(sr, sc, nines);
            return nines.size();
        }
    }

    static void dfs(int r, int c, Set<Integer> nines) {
        if (g[r][c] == 9) { nines.add(r * C + c); return; }
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (g[nr][nc] == g[r][c] + 1) dfs(nr, nc, nines);
        }
    }

    static long paths(int r, int c) {
        if (g[r][c] == 9) return 1;
        long sum = 0;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
            if (g[nr][nc] == g[r][c] + 1) sum += paths(nr, nc);
        }
        return sum;
    }

    static long solve(String data, boolean countPaths) {
        parse(data);
        long total = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (g[r][c] == 0) total += countFrom(r, c, countPaths);
        }
        return total;
    }

    // space: O(R*C)
    // time:  O(R*C)
    static long p1(String data) { return solve(data, false); }

    // space: O(R*C)
    // time:  O(R*C)
    static long p2(String data) { return solve(data, true); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
