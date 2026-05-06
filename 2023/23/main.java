// https://adventofcode.com/2023/day/23
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static char[][] g;
    static int R, C;
    static int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};

    static void parse(String data) {
        String[] lines = data.split("\n");
        R = lines.length; C = lines[0].length();
        g = new char[R][];
        for (int i = 0; i < R; i++) g[i] = lines[i].toCharArray();
    }

    // Build compressed junction graph. Returns map from node id to list of (neighbor, distance).
    static Map<Integer, List<int[]>> buildGraph(boolean directed) {
        Map<Integer, Integer> nodeId = new HashMap<>();
        // junctions are start, end, and cells with > 2 walkable neighbors.
        List<int[]> nodes = new ArrayList<>();
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (g[r][c] == '#') continue;
            int n = 0;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C && g[nr][nc] != '#') n++;
            }
            if (n > 2 || (r == 0) || (r == R - 1)) {
                nodeId.put(r * C + c, nodes.size());
                nodes.add(new int[]{r, c});
            }
        }
        Map<Integer, List<int[]>> graph = new HashMap<>();
        for (int i = 0; i < nodes.size(); i++) graph.put(i, new ArrayList<>());
        // BFS-like walk from each junction along corridors
        for (int i = 0; i < nodes.size(); i++) {
            int sr = nodes.get(i)[0], sc = nodes.get(i)[1];
            // explore each direction
            Deque<int[]> stack = new ArrayDeque<>();
            stack.push(new int[]{sr, sc, 0, -1}); // r, c, dist, last_d
            Set<Long> seen = new HashSet<>();
            seen.add((long) sr * 10000 + sc);
            while (!stack.isEmpty()) {
                int[] s = stack.pop();
                int r = s[0], c = s[1], dist = s[2];
                if (dist > 0 && nodeId.containsKey(r * C + c)) {
                    graph.get(i).add(new int[]{nodeId.get(r * C + c), dist});
                    continue;
                }
                char ch = g[r][c];
                int[] dirs = {0, 1, 2, 3};
                if (directed && (ch == '^' || ch == 'v' || ch == '<' || ch == '>')) {
                    int forced = ch == '^' ? 0 : ch == 'v' ? 1 : ch == '<' ? 2 : 3;
                    dirs = new int[]{forced};
                }
                for (int d : dirs) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= R || nc < 0 || nc >= C) continue;
                    if (g[nr][nc] == '#') continue;
                    long k = (long) nr * 10000 + nc;
                    if (seen.contains(k)) continue;
                    seen.add(k);
                    stack.push(new int[]{nr, nc, dist + 1, d});
                }
            }
        }
        return graph;
    }

    static int[] startEnd = new int[2];
    static int startNode, endNode;

    static long longest(boolean directed) {
        Map<Integer, List<int[]>> graph = buildGraph(directed);
        // Find start and end
        int startCol = -1, endCol = -1;
        for (int c = 0; c < C; c++) {
            if (g[0][c] == '.') startCol = c;
            if (g[R-1][c] == '.') endCol = c;
        }
        // Find node ids for start (0, startCol) and end (R-1, endCol)
        // Need to recompute by re-scanning nodes (since we don't have map back).
        // Just rebuild nodeId here:
        Map<Integer, Integer> nodeId = new HashMap<>();
        int idx = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
            if (g[r][c] == '#') continue;
            int n = 0;
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nr < R && nc >= 0 && nc < C && g[nr][nc] != '#') n++;
            }
            if (n > 2 || (r == 0) || (r == R - 1)) {
                nodeId.put(r * C + c, idx++);
            }
        }
        startNode = nodeId.get(0 * C + startCol);
        endNode = nodeId.get((R-1) * C + endCol);
        // DFS longest path
        boolean[] visited = new boolean[graph.size()];
        return dfs(graph, startNode, visited, 0);
    }

    static long dfs(Map<Integer, List<int[]>> graph, int u, boolean[] visited, long len) {
        if (u == endNode) return len;
        long best = -1;
        visited[u] = true;
        for (int[] e : graph.get(u)) {
            int v = e[0], w = e[1];
            if (!visited[v]) {
                long r = dfs(graph, v, visited, len + w);
                if (r > best) best = r;
            }
        }
        visited[u] = false;
        return best;
    }

    // space: O(R*C)
    // time:  O(N!)
    static long p1(String data) {
        parse(data);
        return longest(true);
    }

    // space: O(R*C)
    // time:  O(N!)
    static long p2(String data) {
        parse(data);
        return longest(false);
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
