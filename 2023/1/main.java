// https://adventofcode.com/2023/day/1
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    // space: O(1)
    // time:  O(n)
    static long p1(String data) {
        long total = 0;
        for (String line : data.split("\n")) {
            int first = -1, last = -1;
            for (char c : line.toCharArray()) {
                if (c >= '0' && c <= '9') {
                    if (first == -1) first = c - '0';
                    last = c - '0';
                }
            }
            if (first != -1) total += first * 10 + last;
        }
        return total;
    }

    static String[] WORDS = {"one","two","three","four","five","six","seven","eight","nine"};

    // space: O(1)
    // time:  O(n)
    static long p2(String data) {
        long total = 0;
        for (String line : data.split("\n")) {
            int first = -1, last = -1;
            for (int i = 0; i < line.length(); i++) {
                char c = line.charAt(i);
                int d = -1;
                if (c >= '0' && c <= '9') d = c - '0';
                else {
                    for (int w = 0; w < 9; w++) {
                        if (line.startsWith(WORDS[w], i)) { d = w + 1; break; }
                    }
                }
                if (d != -1) {
                    if (first == -1) first = d;
                    last = d;
                }
            }
            if (first != -1) total += first * 10 + last;
        }
        return total;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
