// https://adventofcode.com/2024/day/23
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static Map<String, Set<String>> adj;

    static void parse(String data) {
        adj = new HashMap<>();
        for (String line : data.split("\n")) {
            String[] p = line.split("-");
            adj.computeIfAbsent(p[0], k -> new HashSet<>()).add(p[1]);
            adj.computeIfAbsent(p[1], k -> new HashSet<>()).add(p[0]);
        }
    }

    // space: O(V+E)
    // time:  O(V^3)
    static long p1(String data) {
        parse(data);
        Set<String> triples = new HashSet<>();
        for (String a : adj.keySet()) {
            for (String b : adj.get(a)) {
                if (b.compareTo(a) <= 0) continue;
                for (String c : adj.get(b)) {
                    if (c.compareTo(b) <= 0) continue;
                    if (adj.get(a).contains(c)) {
                        if (a.startsWith("t") || b.startsWith("t") || c.startsWith("t")) {
                            triples.add(a + "," + b + "," + c);
                        }
                    }
                }
            }
        }
        return triples.size();
    }

    static List<String> bestClique;

    static void bronKerbosch(Set<String> R, Set<String> P, Set<String> X) {
        if (P.isEmpty() && X.isEmpty()) {
            if (R.size() > bestClique.size()) bestClique = new ArrayList<>(R);
            return;
        }
        // Choose pivot u in P ∪ X with max neighbors in P
        Set<String> PuX = new HashSet<>(P); PuX.addAll(X);
        String pivot = null;
        int maxNbr = -1;
        for (String u : PuX) {
            int n = 0;
            for (String v : P) if (adj.get(u).contains(v)) n++;
            if (n > maxNbr) { maxNbr = n; pivot = u; }
        }
        Set<String> candidates = new HashSet<>(P);
        if (pivot != null) candidates.removeAll(adj.get(pivot));
        for (String v : new ArrayList<>(candidates)) {
            R.add(v);
            Set<String> Pn = new HashSet<>(P); Pn.retainAll(adj.get(v));
            Set<String> Xn = new HashSet<>(X); Xn.retainAll(adj.get(v));
            bronKerbosch(R, Pn, Xn);
            R.remove(v);
            P.remove(v);
            X.add(v);
        }
    }

    // space: O(V+E)
    // time:  O(V*3^(V/3)) worst case
    static String p2(String data) {
        parse(data);
        bestClique = new ArrayList<>();
        bronKerbosch(new HashSet<>(), new HashSet<>(adj.keySet()), new HashSet<>());
        Collections.sort(bestClique);
        return String.join(",", bestClique);
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
