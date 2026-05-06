// https://adventofcode.com/2024/day/14
import java.io.*;
import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class Solution {
    static int W = 101, H = 103;

    static int[][] parse(String data) {
        Pattern pat = Pattern.compile("p=(-?\\d+),(-?\\d+) v=(-?\\d+),(-?\\d+)");
        Matcher m = pat.matcher(data);
        List<int[]> robots = new ArrayList<>();
        while (m.find()) {
            robots.add(new int[]{
                Integer.parseInt(m.group(1)), Integer.parseInt(m.group(2)),
                Integer.parseInt(m.group(3)), Integer.parseInt(m.group(4))
            });
        }
        return robots.toArray(new int[0][]);
    }

    // space: O(N)
    // time:  O(N)
    static long p1(String data) {
        int[][] robots = parse(data);
        int t = 100;
        int q1 = 0, q2 = 0, q3 = 0, q4 = 0;
        int mx = W / 2, my = H / 2;
        for (int[] r : robots) {
            int x = ((r[0] + r[2] * t) % W + W) % W;
            int y = ((r[1] + r[3] * t) % H + H) % H;
            if (x < mx && y < my) q1++;
            else if (x > mx && y < my) q2++;
            else if (x < mx && y > my) q3++;
            else if (x > mx && y > my) q4++;
        }
        return (long) q1 * q2 * q3 * q4;
    }

    // space: O(N)
    // time:  O(W*H * N)
    static long p2(String data) {
        int[][] robots = parse(data);
        // Look for time when robots are most clustered (minimum variance).
        long bestT = 0;
        double bestVar = Double.MAX_VALUE;
        int N = robots.length;
        for (int t = 0; t < W * H; t++) {
            double sx = 0, sy = 0;
            for (int[] r : robots) {
                int x = ((r[0] + r[2] * t) % W + W) % W;
                int y = ((r[1] + r[3] * t) % H + H) % H;
                sx += x; sy += y;
            }
            sx /= N; sy /= N;
            double var = 0;
            for (int[] r : robots) {
                int x = ((r[0] + r[2] * t) % W + W) % W;
                int y = ((r[1] + r[3] * t) % H + H) % H;
                var += (x - sx) * (x - sx) + (y - sy) * (y - sy);
            }
            if (var < bestVar) { bestVar = var; bestT = t; }
        }
        return bestT;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
