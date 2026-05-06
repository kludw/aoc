// https://adventofcode.com/2024/day/9
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    // space: O(N)
    // time:  O(N)
    static long p1(String data) {
        // Build block array
        int total = 0;
        for (char c : data.toCharArray()) total += c - '0';
        int[] disk = new int[total];
        int pos = 0;
        for (int i = 0; i < data.length(); i++) {
            int len = data.charAt(i) - '0';
            int id = (i % 2 == 0) ? i / 2 : -1;
            for (int k = 0; k < len; k++) disk[pos++] = id;
        }
        // Two pointers
        int l = 0, r = total - 1;
        while (l < r) {
            if (disk[l] != -1) { l++; continue; }
            if (disk[r] == -1) { r--; continue; }
            disk[l] = disk[r]; disk[r] = -1;
            l++; r--;
        }
        long sum = 0;
        for (int i = 0; i < total; i++) if (disk[i] != -1) sum += (long) i * disk[i];
        return sum;
    }

    // space: O(N)
    // time:  O(N^2)
    static long p2(String data) {
        // Files and gaps as lists of (start, length)
        // For each file (highest ID first), find leftmost gap that fits before file's position. If found, move.
        List<int[]> files = new ArrayList<>(); // {pos, len}
        List<int[]> gaps = new ArrayList<>();  // {pos, len}
        int p = 0;
        for (int i = 0; i < data.length(); i++) {
            int len = data.charAt(i) - '0';
            if (i % 2 == 0) files.add(new int[]{p, len});
            else if (len > 0) gaps.add(new int[]{p, len});
            p += len;
        }
        // Iterate files from highest ID (last one) to lowest.
        for (int id = files.size() - 1; id >= 0; id--) {
            int[] f = files.get(id);
            int fpos = f[0], flen = f[1];
            for (int gi = 0; gi < gaps.size(); gi++) {
                int[] g = gaps.get(gi);
                if (g[0] >= fpos) break;
                if (g[1] >= flen) {
                    f[0] = g[0];
                    g[0] += flen;
                    g[1] -= flen;
                    break;
                }
            }
        }
        long sum = 0;
        for (int id = 0; id < files.size(); id++) {
            int[] f = files.get(id);
            for (int k = 0; k < f[1]; k++) sum += (long)(f[0] + k) * id;
        }
        return sum;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
