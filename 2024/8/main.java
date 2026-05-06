// https://adventofcode.com/2024/day/8
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int R, C;
    static Map<Character, List<int[]>> antennas;

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length; C = lines[0].length();
        antennas = new HashMap<>();
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            char ch = lines[r].charAt(c);
            if (ch != '.') antennas.computeIfAbsent(ch, k -> new ArrayList<>()).add(new int[]{r, c});
        }
    }

    static boolean inBounds(int r, int c) { return r >= 0 && r < R && c >= 0 && c < C; }

    // space: O(R*C)
    // time:  O(N^2)
    static long p1(String data) {
        parse(data);
        Set<Long> nodes = new HashSet<>();
        for (List<int[]> list : antennas.values()) {
            for (int i = 0; i < list.size(); i++) for (int j = 0; j < list.size(); j++) {
                if (i == j) continue;
                int dr = list.get(i)[0] - list.get(j)[0], dc = list.get(i)[1] - list.get(j)[1];
                int nr = list.get(i)[0] + dr, nc = list.get(i)[1] + dc;
                if (inBounds(nr, nc)) nodes.add((long) nr * C + nc);
            }
        }
        return nodes.size();
    }

    // space: O(R*C)
    // time:  O(N^2 * max(R,C))
    static long p2(String data) {
        parse(data);
        Set<Long> nodes = new HashSet<>();
        for (List<int[]> list : antennas.values()) {
            for (int i = 0; i < list.size(); i++) for (int j = 0; j < list.size(); j++) {
                if (i == j) continue;
                int dr = list.get(i)[0] - list.get(j)[0], dc = list.get(i)[1] - list.get(j)[1];
                int nr = list.get(i)[0], nc = list.get(i)[1];
                while (inBounds(nr, nc)) {
                    nodes.add((long) nr * C + nc);
                    nr += dr; nc += dc;
                }
            }
        }
        return nodes.size();
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
