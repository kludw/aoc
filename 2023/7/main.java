// https://adventofcode.com/2023/day/7
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    // 6 = 5 of kind, 5 = 4 of kind, 4 = full house, 3 = 3 of kind, 2 = 2 pair, 1 = pair, 0 = high
    static int handType(String hand, boolean joker) {
        int[] counts = new int[128];
        int jokers = 0;
        for (char c : hand.toCharArray()) {
            if (joker && c == 'J') jokers++;
            else counts[c]++;
        }
        Integer[] sorted = new Integer[128];
        int n = 0;
        for (int i = 0; i < 128; i++) if (counts[i] > 0) sorted[n++] = counts[i];
        Arrays.sort(sorted, 0, n, Comparator.reverseOrder());
        if (n == 0) { sorted[0] = 0; n = 1; }
        sorted[0] += jokers;
        if (sorted[0] == 5) return 6;
        if (sorted[0] == 4) return 5;
        if (sorted[0] == 3 && sorted[1] == 2) return 4;
        if (sorted[0] == 3) return 3;
        if (sorted[0] == 2 && sorted[1] == 2) return 2;
        if (sorted[0] == 2) return 1;
        return 0;
    }

    static int cardRank(char c, boolean joker) {
        if (joker && c == 'J') return 0;
        switch (c) {
            case 'A': return 14;
            case 'K': return 13;
            case 'Q': return 12;
            case 'J': return 11;
            case 'T': return 10;
            default: return c - '0';
        }
    }

    static long solve(String data, boolean joker) {
        String[] lines = data.split("\n");
        int n = lines.length;
        String[] hands = new String[n];
        long[] bids = new long[n];
        Integer[] idx = new Integer[n];
        for (int i = 0; i < n; i++) {
            String[] parts = lines[i].split(" ");
            hands[i] = parts[0];
            bids[i] = Long.parseLong(parts[1]);
            idx[i] = i;
        }
        Arrays.sort(idx, (a, b) -> {
            int ta = handType(hands[a], joker), tb = handType(hands[b], joker);
            if (ta != tb) return Integer.compare(ta, tb);
            for (int k = 0; k < 5; k++) {
                int ra = cardRank(hands[a].charAt(k), joker);
                int rb = cardRank(hands[b].charAt(k), joker);
                if (ra != rb) return Integer.compare(ra, rb);
            }
            return 0;
        });
        long total = 0;
        for (int rank = 1; rank <= n; rank++) total += rank * bids[idx[rank - 1]];
        return total;
    }

    // space: O(N)
    // time:  O(N log N)
    static long p1(String data) { return solve(data, false); }

    // space: O(N)
    // time:  O(N log N)
    static long p2(String data) { return solve(data, true); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
