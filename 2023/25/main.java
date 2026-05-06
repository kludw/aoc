// https://adventofcode.com/2023/day/25
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static int N;
    static int[] head, nxt, to, cap, capInit;
    static int edgeCnt;

    static int parse(String data) {
        Map<String, Integer> id = new HashMap<>();
        // First pass: assign ids
        for (String line : data.split("\n")) {
            String[] parts = line.split(": ");
            id.computeIfAbsent(parts[0], k -> id.size());
            for (String t : parts[1].split(" ")) id.computeIfAbsent(t, k -> id.size());
        }
        N = id.size();
        // Allocate adjacency list. Each undirected edge = 2 directed.
        // Estimate max edges: count edges first.
        int E = 0;
        for (String line : data.split("\n")) E += line.split(" ").length - 1;
        head = new int[N];
        Arrays.fill(head, -1);
        nxt = new int[2 * E];
        to = new int[2 * E];
        cap = new int[2 * E];
        capInit = new int[2 * E];
        edgeCnt = 0;
        for (String line : data.split("\n")) {
            String[] parts = line.split(": ");
            int u = id.get(parts[0]);
            for (String t : parts[1].split(" ")) {
                int v = id.get(t);
                addEdge(u, v);
            }
        }
        return N;
    }

    static void addEdge(int u, int v) {
        to[edgeCnt] = v; cap[edgeCnt] = 1; nxt[edgeCnt] = head[u]; head[u] = edgeCnt++;
        to[edgeCnt] = u; cap[edgeCnt] = 1; nxt[edgeCnt] = head[v]; head[v] = edgeCnt++;
    }

    static void resetCap() {
        for (int i = 0; i < edgeCnt; i++) cap[i] = 1;
    }

    static int bfsAugment(int s, int t) {
        int[] prevEdge = new int[N];
        Arrays.fill(prevEdge, -2);
        prevEdge[s] = -1;
        Deque<Integer> q = new ArrayDeque<>();
        q.add(s);
        while (!q.isEmpty()) {
            int u = q.poll();
            if (u == t) {
                int v = t;
                while (v != s) {
                    int e = prevEdge[v];
                    cap[e]--;
                    cap[e ^ 1]++;
                    v = to[e ^ 1];
                }
                return 1;
            }
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int w = to[e];
                if (cap[e] > 0 && prevEdge[w] == -2) {
                    prevEdge[w] = e;
                    q.add(w);
                }
            }
        }
        return 0;
    }

    static int maxFlow(int s, int t) {
        resetCap();
        int flow = 0;
        while (true) {
            int p = bfsAugment(s, t);
            if (p == 0) return flow;
            flow += p;
        }
    }

    static int countReachable(int s) {
        boolean[] seen = new boolean[N];
        seen[s] = true;
        int cnt = 1;
        Deque<Integer> q = new ArrayDeque<>();
        q.add(s);
        while (!q.isEmpty()) {
            int u = q.poll();
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (cap[e] > 0 && !seen[v]) { seen[v] = true; cnt++; q.add(v); }
            }
        }
        return cnt;
    }

    // space: O(N + E)
    // time:  O(N * (V + E))
    static long p1(String data) {
        parse(data);
        int s = 0;
        for (int t = 1; t < N; t++) {
            int f = maxFlow(s, t);
            if (f == 3) {
                int sSize = countReachable(s);
                return (long) sSize * (N - sSize);
            }
        }
        return 0;
    }

    // No part 2 on day 25.
    static long p2(String data) { return 0; }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
    }
}
