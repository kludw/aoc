// https://adventofcode.com/2024/day/16
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static char[][] g;
    static int R, C;
    static int sr, sc, er, ec;
    static int[] dr = {0, 1, 0, -1}, dc = {1, 0, -1, 0}; // E, S, W, N

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length; C = lines[0].length();
        g = new char[R][];
        for (int i = 0; i < R; i++) {
            g[i] = lines[i].toCharArray();
            for (int j = 0; j < C; j++) {
                if (g[i][j] == 'S') { sr = i; sc = j; }
                if (g[i][j] == 'E') { er = i; ec = j; }
            }
        }
    }

    static long[][][] dijkstra(int startR, int startC, int[] startDirs) {
        long[][][] dist = new long[R][C][4];
        for (long[][] a : dist) for (long[] b : a) Arrays.fill(b, Long.MAX_VALUE);
        PriorityQueue<long[]> pq = new PriorityQueue<>(Comparator.comparingLong(x -> x[0]));
        for (int d : startDirs) { dist[startR][startC][d] = 0; pq.add(new long[]{0, startR, startC, d}); }
        while (!pq.isEmpty()) {
            long[] cur = pq.poll();
            long cost = cur[0]; int r = (int) cur[1], c = (int) cur[2], d = (int) cur[3];
            if (cost > dist[r][c][d]) continue;
            // forward
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && g[nr][nc] != '#') {
                long nc2 = cost + 1;
                if (nc2 < dist[nr][nc][d]) { dist[nr][nc][d] = nc2; pq.add(new long[]{nc2, nr, nc, d}); }
            }
            // turn
            for (int dd : new int[]{-1, 1}) {
                int nd = (d + dd + 4) % 4;
                long nc2 = cost + 1000;
                if (nc2 < dist[r][c][nd]) { dist[r][c][nd] = nc2; pq.add(new long[]{nc2, r, c, nd}); }
            }
        }
        return dist;
    }

    // space: O(R*C)
    // time:  O(R*C log)
    static long p1(String data) {
        parse(data);
        long[][][] d = dijkstra(sr, sc, new int[]{0});
        long best = Long.MAX_VALUE;
        for (int dd = 0; dd < 4; dd++) best = Math.min(best, d[er][ec][dd]);
        return best;
    }

    // space: O(R*C)
    // time:  O(R*C log)
    static long p2(String data) {
        parse(data);
        long[][][] dStart = dijkstra(sr, sc, new int[]{0});
        long best = Long.MAX_VALUE;
        for (int dd = 0; dd < 4; dd++) best = Math.min(best, dStart[er][ec][dd]);
        // Reverse Dijkstra from end. But edges are: forward -1, turn ±1000. Reverse: from each direction.
        // Equivalent: at end, all 4 directions can be the "final" one. Reverse traversal means starting facing opposite direction and stepping forward goes back in original.
        // Simpler: do Dijkstra from each (er, ec, dd) where dd is reversed direction. Actually let me think.
        // Alternative: for each cell (r, c, d), there's a path through it iff dStart[r][c][d] + dEnd[r][c][d] == best. Build reverse graph and run.
        // Reverse graph: edge from (r, c, d) → (r, c, d') with cost 1000 (turn). And edge from (r, c, d) → (r-dr[d], c-dc[d], d) with cost 1 (we came from there).
        long[][][] dEnd = new long[R][C][4];
        for (long[][] a : dEnd) for (long[] b : a) Arrays.fill(b, Long.MAX_VALUE);
        PriorityQueue<long[]> pq = new PriorityQueue<>(Comparator.comparingLong(x -> x[0]));
        for (int dd = 0; dd < 4; dd++) { dEnd[er][ec][dd] = 0; pq.add(new long[]{0, er, ec, dd}); }
        while (!pq.isEmpty()) {
            long[] cur = pq.poll();
            long cost = cur[0]; int r = (int) cur[1], c = (int) cur[2], d = (int) cur[3];
            if (cost > dEnd[r][c][d]) continue;
            int pr = r - dr[d], pc = c - dc[d];
            if (pr >= 0 && pr < R && pc >= 0 && pc < C && g[pr][pc] != '#') {
                long nc2 = cost + 1;
                if (nc2 < dEnd[pr][pc][d]) { dEnd[pr][pc][d] = nc2; pq.add(new long[]{nc2, pr, pc, d}); }
            }
            for (int diff : new int[]{-1, 1}) {
                int nd = (d + diff + 4) % 4;
                long nc2 = cost + 1000;
                if (nc2 < dEnd[r][c][nd]) { dEnd[r][c][nd] = nc2; pq.add(new long[]{nc2, r, c, nd}); }
            }
        }
        boolean[][] onPath = new boolean[R][C];
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            for (int dd = 0; dd < 4; dd++) {
                if (dStart[r][c][dd] != Long.MAX_VALUE && dEnd[r][c][dd] != Long.MAX_VALUE
                    && dStart[r][c][dd] + dEnd[r][c][dd] == best) {
                    onPath[r][c] = true; break;
                }
            }
        }
        long count = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (onPath[r][c]) count++;
        return count;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
