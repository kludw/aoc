// https://adventofcode.com/2024/day/13
import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class Solution {
    static long solve(String data, long offset) {
        long total = 0;
        Pattern pat = Pattern.compile(
            "Button A: X\\+(\\d+), Y\\+(\\d+)\\s*" +
            "Button B: X\\+(\\d+), Y\\+(\\d+)\\s*" +
            "Prize: X=(\\d+), Y=(\\d+)");
        Matcher m = pat.matcher(data);
        while (m.find()) {
            long ax = Long.parseLong(m.group(1));
            long ay = Long.parseLong(m.group(2));
            long bx = Long.parseLong(m.group(3));
            long by = Long.parseLong(m.group(4));
            long px = Long.parseLong(m.group(5)) + offset;
            long py = Long.parseLong(m.group(6)) + offset;
            long D = ax * by - ay * bx;
            if (D == 0) continue;
            long aNum = px * by - py * bx;
            long bNum = ax * py - ay * px;
            if (aNum % D != 0 || bNum % D != 0) continue;
            long a = aNum / D, b = bNum / D;
            if (a < 0 || b < 0) continue;
            total += 3 * a + b;
        }
        return total;
    }

    // space: O(1)
    // time:  O(N)
    static long p1(String data) { return solve(data, 0); }

    // space: O(1)
    // time:  O(N)
    static long p2(String data) { return solve(data, 10000000000000L); }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
