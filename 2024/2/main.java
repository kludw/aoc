// https://adventofcode.com/2024/day/2
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static boolean isSafe(int[] a) {
        if (a.length < 2) return true;
        int sign = Integer.signum(a[1] - a[0]);
        if (sign == 0) return false;
        for (int i = 1; i < a.length; i++) {
            int d = a[i] - a[i-1];
            if (Integer.signum(d) != sign) return false;
            int ad = Math.abs(d);
            if (ad < 1 || ad > 3) return false;
        }
        return true;
    }

    static int[] removeIdx(int[] a, int idx) {
        int[] r = new int[a.length - 1];
        for (int i = 0, j = 0; i < a.length; i++) if (i != idx) r[j++] = a[i];
        return r;
    }

    // space: O(L)
    // time:  O(N*L)
    static long p1(String data) {
        long count = 0;
        for (String line : data.split("\n")) {
            String[] parts = line.trim().split("\\s+");
            int[] a = new int[parts.length];
            for (int i = 0; i < parts.length; i++) a[i] = Integer.parseInt(parts[i]);
            if (isSafe(a)) count++;
        }
        return count;
    }

    // space: O(L)
    // time:  O(N*L^2)
    static long p2(String data) {
        long count = 0;
        for (String line : data.split("\n")) {
            String[] parts = line.trim().split("\\s+");
            int[] a = new int[parts.length];
            for (int i = 0; i < parts.length; i++) a[i] = Integer.parseInt(parts[i]);
            if (isSafe(a)) { count++; continue; }
            for (int i = 0; i < a.length; i++) {
                if (isSafe(removeIdx(a, i))) { count++; break; }
            }
        }
        return count;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
