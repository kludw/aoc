// https://adventofcode.com/2024/day/22
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static long step(long s) {
        s = (s ^ (s << 6)) & 0xFFFFFF;
        s = (s ^ (s >> 5)) & 0xFFFFFF;
        s = (s ^ (s << 11)) & 0xFFFFFF;
        return s;
    }

    // space: O(N)
    // time:  O(N * 2000)
    static long p1(String data) {
        long sum = 0;
        for (String line : data.split("\n")) {
            long s = Long.parseLong(line);
            for (int i = 0; i < 2000; i++) s = step(s);
            sum += s;
        }
        return sum;
    }

    // space: O(N * 19^4)
    // time:  O(N * 2000)
    static long p2(String data) {
        // Encode sequence of 4 changes (-9..9) into a single int. Use base-19.
        Map<Integer, Long> totals = new HashMap<>();
        for (String line : data.split("\n")) {
            long s = Long.parseLong(line);
            int[] prices = new int[2001];
            prices[0] = (int) (s % 10);
            for (int i = 1; i <= 2000; i++) {
                s = step(s);
                prices[i] = (int) (s % 10);
            }
            Set<Integer> seenSeqs = new HashSet<>();
            int seqKey = 0;
            for (int i = 1; i <= 2000; i++) {
                int delta = prices[i] - prices[i-1] + 9;
                seqKey = (seqKey * 19 + delta) % (19 * 19 * 19 * 19);
                if (i >= 4 && seenSeqs.add(seqKey)) {
                    totals.merge(seqKey, (long) prices[i], Long::sum);
                }
            }
        }
        long best = 0;
        for (long v : totals.values()) if (v > best) best = v;
        return best;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
