// https://adventofcode.com/2024/day/12
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static char[][] g;
    static int R, C;

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length; C = lines[0].length();
        g = new char[R][];
        for (int i = 0; i < R; i++) g[i] = lines[i].toCharArray();
    }

    static char at(int r, int c) {
        if (r < 0 || r >= R || c < 0 || c >= C) return ' ';
        return g[r][c];
    }

    // BFS region containing (r, c). Returns list of cells.
    static List<int[]> region(int r, int c, boolean[][] visited) {
        List<int[]> cells = new ArrayList<>();
        char ch = g[r][c];
        Deque<int[]> q = new ArrayDeque<>();
        q.add(new int[]{r, c});
        visited[r][c] = true;
        int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};
        while (!q.isEmpty()) {
            int[] p = q.poll();
            cells.add(p);
            for (int d = 0; d < 4; d++) {
                int nr = p[0] + dr[d], nc = p[1] + dc[d];
                if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                if (visited[nr][nc] || g[nr][nc] != ch) continue;
                visited[nr][nc] = true;
                q.add(new int[]{nr, nc});
            }
        }
        return cells;
    }

    static long solve(String data, boolean countCorners) {
        parse(data);
        boolean[][] visited = new boolean[R][C];
        long total = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (visited[r][c]) continue;
            List<int[]> cells = region(r, c, visited);
            char ch = g[r][c];
            int area = cells.size();
            int boundary = 0;
            for (int[] p : cells) {
                if (countCorners) {
                    // check 4 corners of cell
                    int[][] dirs = {{-1, -1, -1, 0, 0, -1}, {-1, 1, -1, 0, 0, 1}, {1, -1, 1, 0, 0, -1}, {1, 1, 1, 0, 0, 1}};
                    for (int[] dd : dirs) {
                        char A = at(p[0] + dd[2], p[1] + dd[3]);
                        char B = at(p[0] + dd[4], p[1] + dd[5]);
                        char D = at(p[0] + dd[0], p[1] + dd[1]);
                        boolean inA = (A == ch), inB = (B == ch), inD = (D == ch);
                        if (!inA && !inB) boundary++; // convex
                        else if (inA && inB && !inD) boundary++; // concave
                    }
                } else {
                    // perimeter
                    int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};
                    for (int d = 0; d < 4; d++) {
                        if (at(p[0] + dr[d], p[1] + dc[d]) != ch) boundary++;
                    }
                }
            }
            total += (long) area * boundary;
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
