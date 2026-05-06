// https://adventofcode.com/2024/day/25
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    // space: O(N)
    // time:  O(L*K)
    static long p1(String data) {
        List<int[]> locks = new ArrayList<>();
        List<int[]> keys = new ArrayList<>();
        for (String section : data.split("\n\n")) {
            String[] lines = section.split("\n");
            int R = lines.length, C = lines[0].length();
            int[] heights = new int[C];
            boolean isLock = lines[0].chars().allMatch(c -> c == '#');
            for (int c = 0; c < C; c++) {
                int h = 0;
                for (int r = 0; r < R; r++) if (lines[r].charAt(c) == '#') h++;
                heights[c] = h - 1; // exclude the all-# row
            }
            (isLock ? locks : keys).add(heights);
        }
        int max = 5; // standard 7-row schematic, height max = 5
        long count = 0;
        for (int[] lock : locks) {
            for (int[] key : keys) {
                boolean ok = true;
                for (int i = 0; i < lock.length; i++) {
                    if (lock[i] + key[i] > max) { ok = false; break; }
                }
                if (ok) count++;
            }
        }
        return count;
    }

    static long p2(String data) { return 0; } // No part 2 on day 25.

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
    }
}
