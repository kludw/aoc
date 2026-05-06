// https://adventofcode.com/2023/day/22
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int[][] bricks;
    static List<Set<Integer>> supports, supportedBy;

    static void simulate(String data) {
        String[] lines = data.split("\n");
        int n = lines.length;
        bricks = new int[n][6];
        for (int i = 0; i < n; i++) {
            String[] sides = lines[i].split("~");
            String[] a = sides[0].split(",");
            String[] b = sides[1].split(",");
            int x1 = Integer.parseInt(a[0]), y1 = Integer.parseInt(a[1]), z1 = Integer.parseInt(a[2]);
            int x2 = Integer.parseInt(b[0]), y2 = Integer.parseInt(b[1]), z2 = Integer.parseInt(b[2]);
            bricks[i][0] = Math.min(x1, x2); bricks[i][3] = Math.max(x1, x2);
            bricks[i][1] = Math.min(y1, y2); bricks[i][4] = Math.max(y1, y2);
            bricks[i][2] = Math.min(z1, z2); bricks[i][5] = Math.max(z1, z2);
        }
        // Sort by min z
        Integer[] idx = new Integer[n];
        for (int i = 0; i < n; i++) idx[i] = i;
        Arrays.sort(idx, (a, b) -> Integer.compare(bricks[a][2], bricks[b][2]));

        // Find max x, y for height map.
        int maxX = 0, maxY = 0;
        for (int[] b : bricks) { maxX = Math.max(maxX, b[3]); maxY = Math.max(maxY, b[4]); }
        int[][] heightMap = new int[maxX + 1][maxY + 1]; // top z (default 0 = ground)
        int[][] topBrick = new int[maxX + 1][maxY + 1]; // brick id at top, -1 if ground
        for (int x = 0; x <= maxX; x++) Arrays.fill(topBrick[x], -1);

        // Place each brick in sorted order.
        // After: bricks[i] is at its rest position (lowered).
        // supports[i] = bricks that i supports (above)
        // supportedBy[i] = bricks that support i (below)
        supports = new ArrayList<>();
        supportedBy = new ArrayList<>();
        for (int i = 0; i < n; i++) { supports.add(new HashSet<>()); supportedBy.add(new HashSet<>()); }

        for (int id : idx) {
            int[] br = bricks[id];
            int xs = br[0], ys = br[1], xe = br[3], ye = br[4];
            int height = br[5] - br[2] + 1;
            int newZs = 0;
            for (int x = xs; x <= xe; x++) for (int y = ys; y <= ye; y++) {
                if (heightMap[x][y] > newZs) newZs = heightMap[x][y];
            }
            newZs++;
            int newZe = newZs + height - 1;
            // Find supporters: bricks at heightMap[x][y] == newZs - 1
            for (int x = xs; x <= xe; x++) for (int y = ys; y <= ye; y++) {
                if (heightMap[x][y] == newZs - 1 && topBrick[x][y] >= 0) {
                    int sup = topBrick[x][y];
                    if (sup != id) {
                        supports.get(sup).add(id);
                        supportedBy.get(id).add(sup);
                    }
                }
            }
            // Update heightMap and topBrick
            for (int x = xs; x <= xe; x++) for (int y = ys; y <= ye; y++) {
                heightMap[x][y] = newZe;
                topBrick[x][y] = id;
            }
            // Update brick position
            br[2] = newZs;
            br[5] = newZe;
        }
    }

    // space: O(N^2)
    // time:  O(N * settle)
    static long p1(String data) {
        simulate(data);
        int n = bricks.length;
        long safe = 0;
        for (int i = 0; i < n; i++) {
            boolean ok = true;
            for (int j : supports.get(i)) {
                if (supportedBy.get(j).size() == 1) { ok = false; break; }
            }
            if (ok) safe++;
        }
        return safe;
    }

    // space: O(N^2)
    // time:  O(N^2)
    static long p2(String data) {
        simulate(data);
        int n = bricks.length;
        long total = 0;
        for (int i = 0; i < n; i++) {
            // BFS: remove i, count cascading falls
            Set<Integer> fallen = new HashSet<>();
            fallen.add(i);
            Deque<Integer> q = new ArrayDeque<>();
            q.add(i);
            while (!q.isEmpty()) {
                int cur = q.poll();
                for (int up : supports.get(cur)) {
                    if (fallen.contains(up)) continue;
                    if (fallen.containsAll(supportedBy.get(up))) {
                        fallen.add(up);
                        q.add(up);
                    }
                }
            }
            total += fallen.size() - 1; // exclude i itself
        }
        return total;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
