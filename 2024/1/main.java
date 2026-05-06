// https://adventofcode.com/2024/day/1
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int[][] parse(String data) {
        String[] lines = data.split("\n");
        int n = lines.length;
        int[] a = new int[n], b = new int[n];
        for (int i = 0; i < n; i++) {
            String[] p = lines[i].trim().split("\\s+");
            a[i] = Integer.parseInt(p[0]);
            b[i] = Integer.parseInt(p[1]);
        }
        return new int[][]{a, b};
    }

    // space: O(N)
    // time:  O(N log N)
    static long p1(String data) {
        int[][] ab = parse(data);
        int[] a = ab[0], b = ab[1];
        Arrays.sort(a); Arrays.sort(b);
        long total = 0;
        for (int i = 0; i < a.length; i++) total += Math.abs(a[i] - b[i]);
        return total;
    }

    // space: O(N)
    // time:  O(N)
    static long p2(String data) {
        int[][] ab = parse(data);
        Map<Integer, Integer> count = new HashMap<>();
        for (int v : ab[1]) count.merge(v, 1, Integer::sum);
        long total = 0;
        for (int v : ab[0]) total += (long) v * count.getOrDefault(v, 0);
        return total;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
