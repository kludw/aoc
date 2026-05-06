// https://adventofcode.com/2023/day/4
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int matchesIn(String line) {
        String body = line.substring(line.indexOf(':') + 1);
        String[] sides = body.split("\\|");
        Set<Integer> winners = new HashSet<>();
        for (String s : sides[0].trim().split("\\s+")) winners.add(Integer.parseInt(s));
        int matches = 0;
        for (String s : sides[1].trim().split("\\s+")) {
            if (winners.contains(Integer.parseInt(s))) matches++;
        }
        return matches;
    }

    // space: O(W)
    // time:  O(n*W)
    static long p1(String data) {
        long sum = 0;
        for (String line : data.split("\n")) {
            int m = matchesIn(line);
            if (m > 0) sum += 1L << (m - 1);
        }
        return sum;
    }

    // space: O(n)
    // time:  O(n*W)
    static long p2(String data) {
        String[] lines = data.split("\n");
        int n = lines.length;
        long[] copies = new long[n];
        Arrays.fill(copies, 1);
        for (int i = 0; i < n; i++) {
            int m = matchesIn(lines[i]);
            for (int j = 1; j <= m && i + j < n; j++) copies[i + j] += copies[i];
        }
        long total = 0;
        for (long c : copies) total += c;
        return total;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
