// https://adventofcode.com/2024/day/15
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int[] dr = new int[256], dc = new int[256];
    static {
        dr['^'] = -1; dr['v'] = 1; dr['<'] = 0; dr['>'] = 0;
        dc['^'] = 0; dc['v'] = 0; dc['<'] = -1; dc['>'] = 1;
    }

    // space: O(R*C)
    // time:  O(R*C * |moves|)
    static long p1(String data) {
        String[] sections = data.split("\n\n");
        String[] mapLines = sections[0].split("\n");
        int R = mapLines.length, C = mapLines[0].length();
        char[][] g = new char[R][];
        int rr = 0, cc = 0;
        for (int i = 0; i < R; i++) {
            g[i] = mapLines[i].toCharArray();
            for (int j = 0; j < C; j++) if (g[i][j] == '@') { rr = i; cc = j; }
        }
        String moves = sections[1].replaceAll("\\s+", "");
        for (char m : moves.toCharArray()) {
            int dr1 = dr[m], dc1 = dc[m];
            // Find first empty or wall in direction
            int nr = rr + dr1, nc = cc + dc1;
            int er = nr, ec = nc;
            while (g[er][ec] == 'O') { er += dr1; ec += dc1; }
            if (g[er][ec] == '#') continue;
            // shift: empty at (er, ec); robot moves to (nr, nc); intermediate boxes shift by 1.
            g[er][ec] = 'O';
            g[nr][nc] = '@';
            g[rr][cc] = '.';
            // But if no boxes were pushed (er == nr, ec == nc), then we just placed O wrongly. Fix:
            if (er == nr && ec == nc) g[nr][nc] = '@';
            rr = nr; cc = nc;
        }
        long sum = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (g[r][c] == 'O') sum += 100L * r + c;
        return sum;
    }

    static char[][] g2;
    // For part 2: try to push from (r, c) in direction (dr, dc). Returns true if successful.
    // Modifies g2 in place if successful.
    static boolean canMove(int r, int c, int dr1, int dc1, Set<Long> moved) {
        char ch = g2[r][c];
        if (ch == '#') return false;
        if (ch == '.') return true;
        long key = (long) r * 10000 + c;
        if (moved.contains(key)) return true;
        moved.add(key);
        // Find pair if box
        if (ch == '[') {
            // pair at (r, c+1)
            if (!canMove(r + dr1, c + dc1, dr1, dc1, moved)) return false;
            if (dc1 == 0) {
                // vertical: also push the right half
                if (!canMove(r, c + 1, dr1, dc1, moved)) return false;
            }
            return true;
        }
        if (ch == ']') {
            if (!canMove(r + dr1, c + dc1, dr1, dc1, moved)) return false;
            if (dc1 == 0) {
                if (!canMove(r, c - 1, dr1, dc1, moved)) return false;
            }
            return true;
        }
        if (ch == '@') {
            return canMove(r + dr1, c + dc1, dr1, dc1, moved);
        }
        return false;
    }

    static void doMove(int dr1, int dc1, Set<Long> moved) {
        // Sort cells by direction so we move farthest first.
        List<long[]> cells = new ArrayList<>();
        for (long k : moved) cells.add(new long[]{k / 10000, k % 10000});
        cells.sort((a, b) -> {
            if (dr1 != 0) return dr1 > 0 ? Long.compare(b[0], a[0]) : Long.compare(a[0], b[0]);
            return dc1 > 0 ? Long.compare(b[1], a[1]) : Long.compare(a[1], b[1]);
        });
        for (long[] p : cells) {
            int r = (int) p[0], c = (int) p[1];
            char ch = g2[r][c];
            g2[r + dr1][c + dc1] = ch;
            g2[r][c] = '.';
        }
    }

    // space: O(R*C)
    // time:  O(R*C * |moves|)
    static long p2(String data) {
        String[] sections = data.split("\n\n");
        String[] mapLines = sections[0].split("\n");
        int R = mapLines.length, C = mapLines[0].length() * 2;
        g2 = new char[R][C];
        int rr = 0, cc = 0;
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < mapLines[r].length(); c++) {
                char ch = mapLines[r].charAt(c);
                if (ch == '#') { g2[r][2*c] = '#'; g2[r][2*c+1] = '#'; }
                else if (ch == 'O') { g2[r][2*c] = '['; g2[r][2*c+1] = ']'; }
                else if (ch == '.') { g2[r][2*c] = '.'; g2[r][2*c+1] = '.'; }
                else if (ch == '@') { g2[r][2*c] = '@'; g2[r][2*c+1] = '.'; rr = r; cc = 2*c; }
            }
        }
        String moves = sections[1].replaceAll("\\s+", "");
        for (char m : moves.toCharArray()) {
            int dr1 = dr[m], dc1 = dc[m];
            Set<Long> moved = new HashSet<>();
            if (canMove(rr, cc, dr1, dc1, moved)) {
                doMove(dr1, dc1, moved);
                rr += dr1; cc += dc1;
            }
        }
        long sum = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (g2[r][c] == '[') sum += 100L * r + c;
        return sum;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
