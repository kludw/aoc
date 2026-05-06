// https://adventofcode.com/2023/day/3
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static char[][] grid;
    static int R, C;

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length;
        C = lines[0].length();
        grid = new char[R][];
        for (int i = 0; i < R; i++) grid[i] = lines[i].toCharArray();
    }

    static boolean isSymbol(char c) { return c != '.' && (c < '0' || c > '9'); }

    // space: O(R*C)
    // time:  O(R*C)
    static long p1(String data) {
        parse(data);
        long sum = 0;
        for (int r = 0; r < R; r++) {
            int c = 0;
            while (c < C) {
                if (grid[r][c] >= '0' && grid[r][c] <= '9') {
                    int start = c;
                    int num = 0;
                    while (c < C && grid[r][c] >= '0' && grid[r][c] <= '9') {
                        num = num * 10 + (grid[r][c] - '0'); c++;
                    }
                    boolean adj = false;
                    for (int rr = r-1; rr <= r+1 && !adj; rr++)
                        for (int cc = start-1; cc <= c && !adj; cc++)
                            if (rr >= 0 && rr < R && cc >= 0 && cc < C && isSymbol(grid[rr][cc])) adj = true;
                    if (adj) sum += num;
                } else c++;
            }
        }
        return sum;
    }

    // space: O(R*C)
    // time:  O(R*C)
    static long p2(String data) {
        parse(data);
        // For each '*', collect adjacent numbers; if exactly 2, add product to sum.
        // First, find all numbers and their positions.
        Map<Long, Integer> numAt = new HashMap<>(); // encoded (row, startCol) -> value
        Map<Long, Integer> spanLen = new HashMap<>();
        for (int r = 0; r < R; r++) {
            int c = 0;
            while (c < C) {
                if (grid[r][c] >= '0' && grid[r][c] <= '9') {
                    int start = c, num = 0;
                    while (c < C && grid[r][c] >= '0' && grid[r][c] <= '9') {
                        num = num * 10 + (grid[r][c] - '0'); c++;
                    }
                    long key = (long) r * 10000L + start;
                    numAt.put(key, num);
                    spanLen.put(key, c - start);
                } else c++;
            }
        }
        long sum = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (grid[r][c] != '*') continue;
            Set<Long> adj = new HashSet<>();
            for (int rr = r-1; rr <= r+1; rr++) {
                if (rr < 0 || rr >= R) continue;
                for (int cc = c-1; cc <= c+1; cc++) {
                    if (cc < 0 || cc >= C) continue;
                    if (grid[rr][cc] >= '0' && grid[rr][cc] <= '9') {
                        // Find the start of this number
                        int s = cc;
                        while (s > 0 && grid[rr][s-1] >= '0' && grid[rr][s-1] <= '9') s--;
                        adj.add((long) rr * 10000L + s);
                    }
                }
            }
            if (adj.size() == 2) {
                long prod = 1;
                for (long k : adj) prod *= numAt.get(k);
                sum += prod;
            }
        }
        return sum;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
