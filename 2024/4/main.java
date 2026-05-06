// https://adventofcode.com/2024/day/4
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static char[][] grid;
    static int R, C;

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length; C = lines[0].length();
        grid = new char[R][];
        for (int i = 0; i < R; i++) grid[i] = lines[i].toCharArray();
    }

    static char at(int r, int c) {
        if (r < 0 || r >= R || c < 0 || c >= C) return ' ';
        return grid[r][c];
    }

    static boolean matches(int r, int c, int dr, int dc, String s) {
        for (int i = 0; i < s.length(); i++) {
            if (at(r + dr * i, c + dc * i) != s.charAt(i)) return false;
        }
        return true;
    }

    // space: O(R*C)
    // time:  O(R*C)
    static long p1(String data) {
        parse(data);
        long count = 0;
        int[] dr = {-1, -1, -1, 0, 0, 1, 1, 1};
        int[] dc = {-1, 0, 1, -1, 1, -1, 0, 1};
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            for (int d = 0; d < 8; d++) {
                if (matches(r, c, dr[d], dc[d], "XMAS")) count++;
            }
        }
        return count;
    }

    // space: O(R*C)
    // time:  O(R*C)
    static long p2(String data) {
        parse(data);
        long count = 0;
        for (int r = 1; r < R - 1; r++) for (int c = 1; c < C - 1; c++) {
            if (grid[r][c] != 'A') continue;
            // Check the two diagonals each form "MAS" or "SAM"
            char tl = at(r-1, c-1), br = at(r+1, c+1);
            char tr = at(r-1, c+1), bl = at(r+1, c-1);
            boolean d1 = (tl == 'M' && br == 'S') || (tl == 'S' && br == 'M');
            boolean d2 = (tr == 'M' && bl == 'S') || (tr == 'S' && bl == 'M');
            if (d1 && d2) count++;
        }
        return count;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
