// https://adventofcode.com/2023/day/17
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int[] dr = {-1, 0, 1, 0}, dc = {0, 1, 0, -1}; // N, E, S, W

    static long solve(String data, int minStep, int maxStep) {
        String[] lines = data.split("\n");
        int R = lines.length, C = lines[0].length();
        int[][] g = new int[R][C];
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) g[r][c] = lines[r].charAt(c) - '0';
        // State: (r, c, last_dir). 4 dirs (use -1 for start).
        // dist[r][c][d] = min heat to reach (r, c) with last move in direction d.
        int[][][] dist = new int[R][C][4];
        for (int[][] a : dist) for (int[] b : a) Arrays.fill(b, Integer.MAX_VALUE);
        PriorityQueue<int[]> pq = new PriorityQueue<>(Comparator.comparingInt(x -> x[0]));
        // Start: from (0,0), no direction yet; try all initial directions.
        pq.add(new int[]{0, 0, 0, -1});
        while (!pq.isEmpty()) {
            int[] cur = pq.poll();
            int hd = cur[0], r = cur[1], c = cur[2], lastD = cur[3];
            if (r == R - 1 && c == C - 1) return hd;
            if (lastD >= 0 && dist[r][c][lastD] < hd) continue;
            for (int d = 0; d < 4; d++) {
                if (lastD == d) continue; // can't go same direction
                if (lastD >= 0 && (lastD ^ 2) == d) continue; // can't reverse
                int nr = r, nc = c, nh = hd;
                for (int step = 1; step <= maxStep; step++) {
                    nr += dr[d]; nc += dc[d];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C) break;
                    nh += g[nr][nc];
                    if (step >= minStep) {
                        if (nh < dist[nr][nc][d]) {
                            dist[nr][nc][d] = nh;
                            pq.add(new int[]{nh, nr, nc, d});
                        }
                    }
                }
            }
        }
        return -1;
    }

    // space: O(R*C)
    // time:  O(R*C log R*C)
    static long p1(String data) { return solve(data, 1, 3); }

    // space: O(R*C)
    // time:  O(R*C log R*C)
    static long p2(String data) { return solve(data, 4, 10); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
