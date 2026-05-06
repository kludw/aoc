// https://adventofcode.com/2024/day/6
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static char[][] grid;
    static int R, C;
    static int sr, sc;

    static int[] dr = {-1, 0, 1, 0}, dc = {0, 1, 0, -1}; // up, right, down, left

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length; C = lines[0].length();
        grid = new char[R][];
        for (int i = 0; i < R; i++) grid[i] = lines[i].toCharArray();
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) if (grid[r][c] == '^') { sr = r; sc = c; }
    }

    // Returns set of visited positions (encoded as r*C+c). Or null if loops.
    static Set<Integer> walk(int extraR, int extraC) {
        Set<Integer> visited = new HashSet<>();
        Set<Long> states = new HashSet<>();
        int r = sr, c = sc, d = 0;
        while (true) {
            visited.add(r * C + c);
            long state = ((long) r * C + c) * 4 + d;
            if (!states.add(state)) return null; // loop
            int nr = r + dr[d], nc = c + dc[d];
            if (nr < 0 || nr >= R || nc < 0 || nc >= C) break;
            if ((nr == extraR && nc == extraC) || grid[nr][nc] == '#') {
                d = (d + 1) % 4;
            } else {
                r = nr; c = nc;
            }
        }
        return visited;
    }

    // space: O(R*C)
    // time:  O(R*C)
    static long p1(String data) {
        parse(data);
        return walk(-1, -1).size();
    }

    // space: O(R*C)
    // time:  O(P * R*C)
    static long p2(String data) {
        parse(data);
        Set<Integer> path = walk(-1, -1);
        long count = 0;
        for (int p : path) {
            int r = p / C, c = p % C;
            if (r == sr && c == sc) continue;
            if (walk(r, c) == null) count++;
        }
        return count;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
