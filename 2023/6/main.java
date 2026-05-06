// https://adventofcode.com/2023/day/6
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    // Counts integer h with h*(T-h) > D.
    static long ways(long T, long D) {
        // h^2 - T*h + D < 0
        // roots: (T ± sqrt(T^2 - 4D)) / 2
        double disc = (double) T * T - 4.0 * D;
        if (disc <= 0) return 0;
        double sq = Math.sqrt(disc);
        double lo = (T - sq) / 2.0;
        double hi = (T + sq) / 2.0;
        long lo_i = (long) Math.floor(lo) + 1;
        long hi_i = (long) Math.ceil(hi) - 1;
        // Adjust for boundary cases (strict inequality)
        while (lo_i * (T - lo_i) <= D) lo_i++;
        while (hi_i * (T - hi_i) <= D) hi_i--;
        return hi_i - lo_i + 1;
    }

    // space: O(R)
    // time:  O(R)
    static long p1(String data) {
        String[] lines = data.split("\n");
        long[] times = Arrays.stream(lines[0].split(":\\s+")[1].trim().split("\\s+"))
            .mapToLong(Long::parseLong).toArray();
        long[] dists = Arrays.stream(lines[1].split(":\\s+")[1].trim().split("\\s+"))
            .mapToLong(Long::parseLong).toArray();
        long prod = 1;
        for (int i = 0; i < times.length; i++) prod *= ways(times[i], dists[i]);
        return prod;
    }

    // space: O(1)
    // time:  O(1)
    static long p2(String data) {
        String[] lines = data.split("\n");
        long T = Long.parseLong(lines[0].split(":")[1].replaceAll("\\s+", ""));
        long D = Long.parseLong(lines[1].split(":")[1].replaceAll("\\s+", ""));
        return ways(T, D);
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
