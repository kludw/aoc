// https://adventofcode.com/2023/day/10
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static char[][] g;
    static int R, C;
    static int sr, sc;

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length;
        C = lines[0].length();
        g = new char[R][];
        for (int i = 0; i < R; i++) g[i] = lines[i].toCharArray();
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (g[r][c] == 'S') { sr = r; sc = c; }
    }

    // Pipe connections: each pipe at (r, c) connects to two neighbors.
    static int[][] dirs(char p) {
        switch (p) {
            case '|': return new int[][]{{-1, 0}, {1, 0}};
            case '-': return new int[][]{{0, -1}, {0, 1}};
            case 'L': return new int[][]{{-1, 0}, {0, 1}};
            case 'J': return new int[][]{{-1, 0}, {0, -1}};
            case '7': return new int[][]{{1, 0}, {0, -1}};
            case 'F': return new int[][]{{1, 0}, {0, 1}};
        }
        return new int[0][];
    }

    // Determine the actual pipe shape at S based on its neighbors.
    static char inferS() {
        boolean n = false, s = false, e = false, w = false;
        if (sr > 0) {
            char p = g[sr-1][sc];
            for (int[] d : dirs(p)) if (d[0] == 1 && d[1] == 0) n = true;
        }
        if (sr < R-1) {
            char p = g[sr+1][sc];
            for (int[] d : dirs(p)) if (d[0] == -1 && d[1] == 0) s = true;
        }
        if (sc > 0) {
            char p = g[sr][sc-1];
            for (int[] d : dirs(p)) if (d[0] == 0 && d[1] == 1) w = true;
        }
        if (sc < C-1) {
            char p = g[sr][sc+1];
            for (int[] d : dirs(p)) if (d[0] == 0 && d[1] == -1) e = true;
        }
        if (n && s) return '|';
        if (e && w) return '-';
        if (n && e) return 'L';
        if (n && w) return 'J';
        if (s && w) return '7';
        if (s && e) return 'F';
        return '.';
    }

    // Returns list of (r, c) on loop in order.
    static List<int[]> walkLoop() {
        char sShape = inferS();
        g[sr][sc] = sShape;
        List<int[]> path = new ArrayList<>();
        int cr = sr, cc = sc;
        int pr = -1, pc = -1;
        while (true) {
            path.add(new int[]{cr, cc});
            int nr = -1, nc = -1;
            for (int[] d : dirs(g[cr][cc])) {
                int rr = cr + d[0], ccc = cc + d[1];
                if (rr == pr && ccc == pc) continue;
                nr = rr; nc = ccc;
                break;
            }
            pr = cr; pc = cc;
            cr = nr; cc = nc;
            if (cr == sr && cc == sc) break;
        }
        return path;
    }

    // space: O(R*C)
    // time:  O(R*C)
    static long p1(String data) {
        parse(data);
        return walkLoop().size() / 2;
    }

    // space: O(R*C)
    // time:  O(R*C)
    static long p2(String data) {
        parse(data);
        List<int[]> path = walkLoop();
        // Shoelace area
        long area2 = 0;
        for (int i = 0; i < path.size(); i++) {
            int[] a = path.get(i);
            int[] b = path.get((i + 1) % path.size());
            area2 += (long) a[1] * b[0] - (long) b[1] * a[0];
        }
        long area = Math.abs(area2) / 2;
        // Pick's: A = I + B/2 - 1 → I = A - B/2 + 1
        return area - path.size() / 2 + 1;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
