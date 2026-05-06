// https://adventofcode.com/2024/day/20
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static long solve(String data, int cheatMax) {
        String[] lines = data.split("\n");
        int R = lines.length, C = lines[0].length();
        char[][] g = new char[R][];
        int sr = 0, sc = 0;
        for (int i = 0; i < R; i++) {
            g[i] = lines[i].toCharArray();
            for (int j = 0; j < C; j++) if (g[i][j] == 'S') { sr = i; sc = j; }
        }
        int[][] dist = new int[R][C];
        for (int[] row : dist) Arrays.fill(row, -1);
        dist[sr][sc] = 0;
        // BFS (track is a single corridor, but BFS works fine).
        Deque<int[]> q = new ArrayDeque<>();
        q.add(new int[]{sr, sc});
        int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};
        while (!q.isEmpty()) {
            int[] cur = q.poll();
            for (int d = 0; d < 4; d++) {
                int nr = cur[0] + dr[d], nc = cur[1] + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                if (g[nr][nc] == '#' || dist[nr][nc] != -1) continue;
                dist[nr][nc] = dist[cur[0]][cur[1]] + 1;
                q.add(new int[]{nr, nc});
            }
        }
        // For each pair of cells with manhattan dist <= cheatMax, count savings >= 100.
        // Since track is one path, iterate cells with dist != -1.
        List<int[]> cells = new ArrayList<>();
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (dist[r][c] != -1) cells.add(new int[]{r, c, dist[r][c]});
        long count = 0;
        for (int i = 0; i < cells.size(); i++) {
            int[] a = cells.get(i);
            for (int j = i + 1; j < cells.size(); j++) {
                int[] b = cells.get(j);
                int md = Math.abs(a[0] - b[0]) + Math.abs(a[1] - b[1]);
                if (md > cheatMax) continue;
                int saving = Math.abs(a[2] - b[2]) - md;
                if (saving >= 100) count++;
            }
        }
        return count;
    }

    // space: O(R*C)
    // time:  O((R*C)^2)
    static long p1(String data) { return solve(data, 2); }

    // space: O(R*C)
    // time:  O((R*C)^2)
    static long p2(String data) { return solve(data, 20); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
