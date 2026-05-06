// https://adventofcode.com/2023/day/18
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    // Direction encoding: 0=R, 1=D, 2=L, 3=U
    static int[] dr = {0, 1, 0, -1}, dc = {1, 0, -1, 0};

    static long computeArea(List<int[]> moves) {
        long x = 0, y = 0;
        long area2 = 0; // 2 * signed area
        long perim = 0;
        for (int[] m : moves) {
            int d = m[0], n = m[1];
            long nx = x + (long) dc[d] * n;
            long ny = y + (long) dr[d] * n;
            area2 += x * ny - nx * y;
            perim += n;
            x = nx; y = ny;
        }
        long area = Math.abs(area2) / 2;
        // Pick's: A = I + B/2 - 1, want I + B = A + B/2 + 1
        return area + perim / 2 + 1;
    }

    // space: O(N)
    // time:  O(N)
    static long p1(String data) {
        List<int[]> moves = new ArrayList<>();
        for (String line : data.split("\n")) {
            String[] parts = line.split(" ");
            int d = "RDLU".indexOf(parts[0].charAt(0));
            int n = Integer.parseInt(parts[1]);
            moves.add(new int[]{d, n});
        }
        return computeArea(moves);
    }

    // space: O(N)
    // time:  O(N)
    static long p2(String data) {
        List<int[]> moves = new ArrayList<>();
        for (String line : data.split("\n")) {
            int s = line.indexOf('#');
            String hex = line.substring(s + 1, s + 7);
            int n = Integer.parseInt(hex.substring(0, 5), 16);
            int d = hex.charAt(5) - '0'; // 0=R, 1=D, 2=L, 3=U
            moves.add(new int[]{d, n});
        }
        return computeArea(moves);
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
