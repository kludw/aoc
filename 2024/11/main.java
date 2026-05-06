// https://adventofcode.com/2024/day/11
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static Map<Long, Long> memo = new HashMap<>();

    static long count(long stone, int blinks) {
        if (blinks == 0) return 1;
        long key = stone * 100 + blinks;
        Long v = memo.get(key);
        if (v != null) return v;
        long r;
        if (stone == 0) r = count(1, blinks - 1);
        else {
            int d = (int) Math.floor(Math.log10(stone)) + 1;
            if (d % 2 == 0) {
                long pow = 1;
                for (int i = 0; i < d / 2; i++) pow *= 10;
                r = count(stone / pow, blinks - 1) + count(stone % pow, blinks - 1);
            } else {
                r = count(stone * 2024, blinks - 1);
            }
        }
        memo.put(key, r);
        return r;
    }

    static long solve(String data, int blinks) {
        memo.clear();
        long total = 0;
        for (String s : data.split("\\s+")) total += count(Long.parseLong(s), blinks);
        return total;
    }

    // space: O(states)
    // time:  O(states)
    static long p1(String data) { return solve(data, 25); }

    // space: O(states)
    // time:  O(states)
    static long p2(String data) { return solve(data, 75); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
