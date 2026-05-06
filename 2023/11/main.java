// https://adventofcode.com/2023/day/11
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static long solve(String data, long factor) {
        String[] lines = data.split("\n");
        int R = lines.length, C = lines[0].length();
        boolean[] emptyRow = new boolean[R];
        boolean[] emptyCol = new boolean[C];
        Arrays.fill(emptyRow, true);
        Arrays.fill(emptyCol, true);
        List<int[]> gals = new ArrayList<>();
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (lines[r].charAt(c) == '#') {
                emptyRow[r] = false;
                emptyCol[c] = false;
                gals.add(new int[]{r, c});
            }
        }
        long total = 0;
        for (int i = 0; i < gals.size(); i++) {
            for (int j = i + 1; j < gals.size(); j++) {
                int r1 = gals.get(i)[0], c1 = gals.get(i)[1];
                int r2 = gals.get(j)[0], c2 = gals.get(j)[1];
                int rlo = Math.min(r1, r2), rhi = Math.max(r1, r2);
                int clo = Math.min(c1, c2), chi = Math.max(c1, c2);
                long d = (rhi - rlo) + (chi - clo);
                for (int r = rlo + 1; r < rhi; r++) if (emptyRow[r]) d += factor - 1;
                for (int c = clo + 1; c < chi; c++) if (emptyCol[c]) d += factor - 1;
                total += d;
            }
        }
        return total;
    }

    // space: O(N)
    // time:  O(N^2 * (R+C))
    static long p1(String data) { return solve(data, 2); }

    // space: O(N)
    // time:  O(N^2 * (R+C))
    static long p2(String data) { return solve(data, 1000000); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
