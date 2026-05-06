// https://adventofcode.com/2023/day/9
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static long extrapolate(long[] seq, boolean back) {
        boolean allZero = true;
        for (long v : seq) if (v != 0) { allZero = false; break; }
        if (allZero) return 0;
        long[] diff = new long[seq.length - 1];
        for (int i = 0; i < diff.length; i++) diff[i] = seq[i + 1] - seq[i];
        long next = extrapolate(diff, back);
        return back ? seq[0] - next : seq[seq.length - 1] + next;
    }

    static long solve(String data, boolean back) {
        long total = 0;
        for (String line : data.split("\n")) {
            String[] parts = line.trim().split("\\s+");
            long[] seq = new long[parts.length];
            for (int i = 0; i < parts.length; i++) seq[i] = Long.parseLong(parts[i]);
            total += extrapolate(seq, back);
        }
        return total;
    }

    // space: O(N)
    // time:  O(N^2)
    static long p1(String data) { return solve(data, false); }

    // space: O(N)
    // time:  O(N^2)
    static long p2(String data) { return solve(data, true); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
