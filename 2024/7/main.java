// https://adventofcode.com/2024/day/7
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    // Reverse search: try to peel off the last operation. If target is achievable from numbers[0..i], return true.
    // For each step i (from end), try:
    //  - subtract last (if remaining >= 0, recurse on i-1 with new target)
    //  - divide last (if exactly divisible)
    //  - concat: if target ends with last's digits, strip them
    static boolean canMake(long target, long[] nums, int i, boolean withConcat) {
        if (i == 0) return target == nums[0];
        long n = nums[i];
        // multiply (reverse: divide)
        if (target % n == 0 && canMake(target / n, nums, i - 1, withConcat)) return true;
        // add (reverse: subtract)
        if (target > n && canMake(target - n, nums, i - 1, withConcat)) return true;
        // concat (reverse: strip)
        if (withConcat) {
            long pow = 1;
            long tmp = n;
            while (tmp > 0) { pow *= 10; tmp /= 10; }
            if ((target - n) % pow == 0 && target > n) {
                if (canMake((target - n) / pow, nums, i - 1, withConcat)) return true;
            }
        }
        return false;
    }

    static long solve(String data, boolean withConcat) {
        long total = 0;
        for (String line : data.split("\n")) {
            String[] parts = line.split(": ");
            long target = Long.parseLong(parts[0]);
            String[] sn = parts[1].split(" ");
            long[] nums = new long[sn.length];
            for (int i = 0; i < sn.length; i++) nums[i] = Long.parseLong(sn[i]);
            if (canMake(target, nums, nums.length - 1, withConcat)) total += target;
        }
        return total;
    }

    // space: O(L)
    // time:  O(N * 2^L)
    static long p1(String data) { return solve(data, false); }

    // space: O(L)
    // time:  O(N * 3^L)
    static long p2(String data) { return solve(data, true); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
