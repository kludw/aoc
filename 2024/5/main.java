// https://adventofcode.com/2024/day/5
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static Set<Long> rules;
    static List<int[]> updates;

    static void parse(String data) {
        rules = new HashSet<>();
        updates = new ArrayList<>();
        String[] sections = data.split("\n\n");
        for (String line : sections[0].split("\n")) {
            String[] p = line.split("\\|");
            int a = Integer.parseInt(p[0]), b = Integer.parseInt(p[1]);
            rules.add((long) a * 10000 + b);
        }
        for (String line : sections[1].split("\n")) {
            String[] p = line.split(",");
            int[] u = new int[p.length];
            for (int i = 0; i < p.length; i++) u[i] = Integer.parseInt(p[i]);
            updates.add(u);
        }
    }

    static boolean isValid(int[] u) {
        for (int i = 0; i < u.length; i++) for (int j = i + 1; j < u.length; j++) {
            // Need rule that u[i] should come before u[j]; check no rule says opposite.
            if (rules.contains((long) u[j] * 10000 + u[i])) return false;
        }
        return true;
    }

    // space: O(R + N)
    // time:  O(N * L^2)
    static long p1(String data) {
        parse(data);
        long sum = 0;
        for (int[] u : updates) if (isValid(u)) sum += u[u.length / 2];
        return sum;
    }

    // space: O(R + N)
    // time:  O(N * L^2 log L)
    static long p2(String data) {
        parse(data);
        long sum = 0;
        for (int[] u : updates) {
            if (isValid(u)) continue;
            Integer[] boxed = new Integer[u.length];
            for (int i = 0; i < u.length; i++) boxed[i] = u[i];
            Arrays.sort(boxed, (a, b) -> {
                if (rules.contains((long) a * 10000 + b)) return -1;
                if (rules.contains((long) b * 10000 + a)) return 1;
                return 0;
            });
            sum += boxed[boxed.length / 2];
        }
        return sum;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
