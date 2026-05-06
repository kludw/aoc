// https://adventofcode.com/2024/day/19
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static String[] towels;
    static String[] designs;

    static void parse(String data) {
        String[] sections = data.split("\n\n");
        towels = sections[0].split(", ");
        designs = sections[1].split("\n");
    }

    static long ways(String d) {
        int n = d.length();
        long[] dp = new long[n + 1];
        dp[0] = 1;
        for (int i = 1; i <= n; i++) {
            for (String t : towels) {
                int tl = t.length();
                if (i - tl >= 0 && d.startsWith(t, i - tl)) {
                    dp[i] += dp[i - tl];
                }
            }
        }
        return dp[n];
    }

    // space: O(N)
    // time:  O(D * N * T)
    static long p1(String data) {
        parse(data);
        long count = 0;
        for (String d : designs) if (ways(d) > 0) count++;
        return count;
    }

    // space: O(N)
    // time:  O(D * N * T)
    static long p2(String data) {
        parse(data);
        long total = 0;
        for (String d : designs) total += ways(d);
        return total;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
