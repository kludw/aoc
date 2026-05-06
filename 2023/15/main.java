// https://adventofcode.com/2023/day/15
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int hash(String s) {
        int v = 0;
        for (char c : s.toCharArray()) v = ((v + c) * 17) % 256;
        return v;
    }

    // space: O(1)
    // time:  O(n)
    static long p1(String data) {
        long sum = 0;
        for (String s : data.split(",")) sum += hash(s);
        return sum;
    }

    // space: O(boxes*lenses)
    // time:  O(n*boxes_lenses)
    static long p2(String data) {
        List<String[]>[] boxes = new List[256];
        for (int i = 0; i < 256; i++) boxes[i] = new ArrayList<>();
        for (String step : data.split(",")) {
            if (step.endsWith("-")) {
                String label = step.substring(0, step.length() - 1);
                int b = hash(label);
                boxes[b].removeIf(x -> x[0].equals(label));
            } else {
                String[] parts = step.split("=");
                String label = parts[0];
                String f = parts[1];
                int b = hash(label);
                boolean replaced = false;
                for (String[] lens : boxes[b]) {
                    if (lens[0].equals(label)) { lens[1] = f; replaced = true; break; }
                }
                if (!replaced) boxes[b].add(new String[]{label, f});
            }
        }
        long total = 0;
        for (int b = 0; b < 256; b++) {
            for (int slot = 0; slot < boxes[b].size(); slot++) {
                total += (long)(b + 1) * (slot + 1) * Long.parseLong(boxes[b].get(slot)[1]);
            }
        }
        return total;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
