// https://adventofcode.com/2023/day/5
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static long[] seeds;
    static List<List<long[]>> maps; // each map is list of {dst, src, len}

    static void parse(String data) {
        String[] sections = data.split("\n\n");
        seeds = Arrays.stream(sections[0].split(":\\s*")[1].trim().split("\\s+"))
            .mapToLong(Long::parseLong).toArray();
        maps = new ArrayList<>();
        for (int i = 1; i < sections.length; i++) {
            List<long[]> m = new ArrayList<>();
            String[] lines = sections[i].split("\n");
            for (int j = 1; j < lines.length; j++) {
                long[] parts = Arrays.stream(lines[j].trim().split("\\s+"))
                    .mapToLong(Long::parseLong).toArray();
                m.add(parts);
            }
            maps.add(m);
        }
    }

    static long mapValue(long v, List<long[]> m) {
        for (long[] r : m) {
            if (v >= r[1] && v < r[1] + r[2]) return r[0] + (v - r[1]);
        }
        return v;
    }

    // space: O(M)
    // time:  O(N*M)
    static long p1(String data) {
        parse(data);
        long best = Long.MAX_VALUE;
        for (long s : seeds) {
            long v = s;
            for (List<long[]> m : maps) v = mapValue(v, m);
            if (v < best) best = v;
        }
        return best;
    }

    // space: O(N)
    // time:  O(N*M)
    static long p2(String data) {
        parse(data);
        // Seed ranges as [start, end) pairs
        List<long[]> ranges = new ArrayList<>();
        for (int i = 0; i < seeds.length; i += 2) {
            ranges.add(new long[]{seeds[i], seeds[i] + seeds[i + 1]});
        }
        for (List<long[]> m : maps) {
            List<long[]> next = new ArrayList<>();
            for (long[] r : ranges) {
                long lo = r[0], hi = r[1];
                List<long[]> remaining = new ArrayList<>();
                remaining.add(new long[]{lo, hi});
                for (long[] mr : m) {
                    long src_lo = mr[1], src_hi = mr[1] + mr[2], dst = mr[0];
                    List<long[]> still = new ArrayList<>();
                    for (long[] cur : remaining) {
                        long a = cur[0], b = cur[1];
                        // intersection [max(a, src_lo), min(b, src_hi))
                        long inter_lo = Math.max(a, src_lo);
                        long inter_hi = Math.min(b, src_hi);
                        if (inter_lo < inter_hi) {
                            // map intersection
                            next.add(new long[]{inter_lo - src_lo + dst, inter_hi - src_lo + dst});
                            // leftover
                            if (a < inter_lo) still.add(new long[]{a, inter_lo});
                            if (inter_hi < b) still.add(new long[]{inter_hi, b});
                        } else {
                            still.add(cur);
                        }
                    }
                    remaining = still;
                }
                next.addAll(remaining);
            }
            ranges = next;
        }
        long best = Long.MAX_VALUE;
        for (long[] r : ranges) if (r[0] < best) best = r[0];
        return best;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
