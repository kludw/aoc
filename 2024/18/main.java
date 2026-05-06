// https://adventofcode.com/2024/day/18
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int N = 71;
    static int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};

    static int[][] parse(String data) {
        String[] lines = data.split("\n");
        int[][] pts = new int[lines.length][2];
        for (int i = 0; i < lines.length; i++) {
            String[] parts = lines[i].split(",");
            pts[i][0] = Integer.parseInt(parts[0]);
            pts[i][1] = Integer.parseInt(parts[1]);
        }
        return pts;
    }

    static int bfs(boolean[][] blocked) {
        int[][] dist = new int[N][N];
        for (int[] row : dist) Arrays.fill(row, -1);
        dist[0][0] = 0;
        Deque<int[]> q = new ArrayDeque<>();
        q.add(new int[]{0, 0});
        while (!q.isEmpty()) {
            int[] cur = q.poll();
            if (cur[0] == N - 1 && cur[1] == N - 1) return dist[cur[0]][cur[1]];
            for (int d = 0; d < 4; d++) {
                int nr = cur[0] + dr[d], nc = cur[1] + dc[d];
                if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
                if (blocked[nr][nc]) continue;
                if (dist[nr][nc] != -1) continue;
                dist[nr][nc] = dist[cur[0]][cur[1]] + 1;
                q.add(new int[]{nr, nc});
            }
        }
        return -1;
    }

    // space: O(N^2)
    // time:  O(N^2)
    static long p1(String data) {
        int[][] pts = parse(data);
        boolean[][] blocked = new boolean[N][N];
        for (int i = 0; i < 1024 && i < pts.length; i++) {
            blocked[pts[i][1]][pts[i][0]] = true; // pt is x,y so [y][x]
        }
        return bfs(blocked);
    }

    // space: O(N^2)
    // time:  O(B * N^2 * log B) -- binary search
    static long p2(String data) {
        int[][] pts = parse(data);
        // Binary search: smallest k such that after k+1 bytes, no path.
        int lo = 1, hi = pts.length;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            boolean[][] blocked = new boolean[N][N];
            for (int i = 0; i <= mid; i++) blocked[pts[i][1]][pts[i][0]] = true;
            if (bfs(blocked) == -1) hi = mid;
            else lo = mid + 1;
        }
        // Output as "x,y"
        int[] p = pts[lo];
        System.out.println("2: " + p[0] + "," + p[1]);
        return -1;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        p2(data);
    }
}
