// https://adventofcode.com/2023/day/16
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static char[][] g;
    static int R, C;
    // Directions: 0=R, 1=D, 2=L, 3=U
    static int[] dr = {0, 1, 0, -1}, dc = {1, 0, -1, 0};

    static int energized(int sr, int sc, int sd) {
        boolean[][][] seen = new boolean[R][C][4];
        Deque<int[]> stack = new ArrayDeque<>();
        stack.push(new int[]{sr, sc, sd});
        while (!stack.isEmpty()) {
            int[] s = stack.pop();
            int r = s[0], c = s[1], d = s[2];
            if (r < 0 || r >= R || c < 0 || c >= C) continue;
            if (seen[r][c][d]) continue;
            seen[r][c][d] = true;
            char ch = g[r][c];
            int[] nds;
            if (ch == '.') nds = new int[]{d};
            else if (ch == '/') {
                // R↔U, D↔L: 0->3, 1->2, 2->1, 3->0
                nds = new int[]{new int[]{3, 2, 1, 0}[d]};
            } else if (ch == '\\') {
                // R->D, D->R, L->U, U->L: 0->1, 1->0, 2->3, 3->2
                nds = new int[]{new int[]{1, 0, 3, 2}[d]};
            } else if (ch == '|') {
                if (d == 0 || d == 2) nds = new int[]{1, 3};
                else nds = new int[]{d};
            } else { // '-'
                if (d == 1 || d == 3) nds = new int[]{0, 2};
                else nds = new int[]{d};
            }
            for (int nd : nds) stack.push(new int[]{r + dr[nd], c + dc[nd], nd});
        }
        int n = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            for (int d = 0; d < 4; d++) if (seen[r][c][d]) { n++; break; }
        }
        return n;
    }

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length; C = lines[0].length();
        g = new char[R][];
        for (int i = 0; i < R; i++) g[i] = lines[i].toCharArray();
    }

    // space: O(R*C)
    // time:  O(R*C)
    static long p1(String data) {
        parse(data);
        return energized(0, 0, 0);
    }

    // space: O(R*C)
    // time:  O((R+C)*R*C)
    static long p2(String data) {
        parse(data);
        int best = 0;
        for (int r = 0; r < R; r++) {
            best = Math.max(best, energized(r, 0, 0));
            best = Math.max(best, energized(r, C - 1, 2));
        }
        for (int c = 0; c < C; c++) {
            best = Math.max(best, energized(0, c, 1));
            best = Math.max(best, energized(R - 1, c, 3));
        }
        return best;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
