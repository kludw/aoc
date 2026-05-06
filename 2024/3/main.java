// https://adventofcode.com/2024/day/3
import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class Solution {
    static final Pattern MUL = Pattern.compile("mul\\((\\d{1,3}),(\\d{1,3})\\)");
    static final Pattern ALL = Pattern.compile("mul\\((\\d{1,3}),(\\d{1,3})\\)|do\\(\\)|don't\\(\\)");

    // space: O(1)
    // time:  O(n)
    static long p1(String data) {
        long sum = 0;
        Matcher m = MUL.matcher(data);
        while (m.find()) {
            sum += Long.parseLong(m.group(1)) * Long.parseLong(m.group(2));
        }
        return sum;
    }

    // space: O(1)
    // time:  O(n)
    static long p2(String data) {
        long sum = 0;
        boolean enabled = true;
        Matcher m = ALL.matcher(data);
        while (m.find()) {
            String t = m.group();
            if (t.equals("do()")) enabled = true;
            else if (t.equals("don't()")) enabled = false;
            else if (enabled) sum += Long.parseLong(m.group(1)) * Long.parseLong(m.group(2));
        }
        return sum;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
