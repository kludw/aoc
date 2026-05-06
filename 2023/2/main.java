// https://adventofcode.com/2023/day/2
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    // Returns max counts of {r, g, b} across all draws of a game.
    static int[] maxCubes(String line) {
        int[] mx = new int[3];
        String body = line.substring(line.indexOf(':') + 1);
        for (String round : body.split(";")) {
            for (String cube : round.split(",")) {
                String[] parts = cube.trim().split(" ");
                int n = Integer.parseInt(parts[0]);
                int idx = parts[1].equals("red") ? 0 : parts[1].equals("green") ? 1 : 2;
                if (n > mx[idx]) mx[idx] = n;
            }
        }
        return mx;
    }

    // space: O(1)
    // time:  O(n)
    static long p1(String data) {
        long sum = 0;
        int gameId = 0;
        for (String line : data.split("\n")) {
            gameId++;
            int[] mx = maxCubes(line);
            if (mx[0] <= 12 && mx[1] <= 13 && mx[2] <= 14) sum += gameId;
        }
        return sum;
    }

    // space: O(1)
    // time:  O(n)
    static long p2(String data) {
        long sum = 0;
        for (String line : data.split("\n")) {
            int[] mx = maxCubes(line);
            sum += (long) mx[0] * mx[1] * mx[2];
        }
        return sum;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
