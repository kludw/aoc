// https://adventofcode.com/2024/day/24
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static class Gate { String a, op, b, out; }

    static Map<String, Boolean> values;
    static List<Gate> gates;
    static Map<String, Gate> outToGate;

    static void parse(String data) {
        values = new HashMap<>();
        gates = new ArrayList<>();
        outToGate = new HashMap<>();
        String[] sections = data.split("\n\n");
        for (String line : sections[0].split("\n")) {
            String[] p = line.split(": ");
            values.put(p[0], p[1].equals("1"));
        }
        for (String line : sections[1].split("\n")) {
            String[] p = line.split(" ");
            Gate g = new Gate();
            g.a = p[0]; g.op = p[1]; g.b = p[2]; g.out = p[4];
            gates.add(g);
            outToGate.put(g.out, g);
        }
    }

    static long p1(String data) {
        parse(data);
        Map<String, Boolean> v = new HashMap<>(values);
        boolean changed = true;
        while (changed) {
            changed = false;
            for (Gate g : gates) {
                if (v.containsKey(g.out)) continue;
                if (!v.containsKey(g.a) || !v.containsKey(g.b)) continue;
                boolean a = v.get(g.a), b = v.get(g.b);
                boolean r;
                switch (g.op) {
                    case "AND": r = a && b; break;
                    case "OR": r = a || b; break;
                    default: r = a ^ b; break;
                }
                v.put(g.out, r);
                changed = true;
            }
        }
        long result = 0;
        for (String w : v.keySet()) {
            if (w.startsWith("z") && v.get(w)) {
                int i = Integer.parseInt(w.substring(1));
                result |= 1L << i;
            }
        }
        return result;
    }

    static String p2(String data) {
        parse(data);
        // Determine highest z
        int maxZ = 0;
        for (String w : outToGate.keySet()) {
            if (w.startsWith("z")) maxZ = Math.max(maxZ, Integer.parseInt(w.substring(1)));
        }
        Set<String> wrong = new TreeSet<>();
        // Build set of inputs used by each gate type
        Map<String, List<String>> inputsTo = new HashMap<>();
        for (Gate g : gates) {
            inputsTo.computeIfAbsent(g.a, k -> new ArrayList<>()).add(g.op);
            inputsTo.computeIfAbsent(g.b, k -> new ArrayList<>()).add(g.op);
        }
        for (Gate g : gates) {
            boolean isXorXY = (g.a.startsWith("x") && g.b.startsWith("y")) || (g.a.startsWith("y") && g.b.startsWith("x"));
            boolean isFirstBit = isXorXY && (g.a.endsWith("00"));
            // Rule 1: z output must be XOR (except z_max)
            if (g.out.startsWith("z") && !g.out.equals("z" + String.format("%02d", maxZ)) && !g.op.equals("XOR")) {
                wrong.add(g.out);
            }
            // Rule 2: XOR not outputting to z must take x/y inputs
            if (g.op.equals("XOR") && !g.out.startsWith("z") && !isXorXY) {
                wrong.add(g.out);
            }
            // Rule 3: XOR with x/y inputs (not first bit) must feed into XOR and AND
            if (g.op.equals("XOR") && isXorXY && !isFirstBit) {
                List<String> uses = inputsTo.getOrDefault(g.out, Collections.emptyList());
                if (!uses.contains("XOR") || !uses.contains("AND")) wrong.add(g.out);
            }
            // Rule 4: AND (not first bit's) must feed into OR only
            if (g.op.equals("AND") && !isFirstBit) {
                List<String> uses = inputsTo.getOrDefault(g.out, Collections.emptyList());
                for (String u : uses) if (!u.equals("OR")) { wrong.add(g.out); break; }
                if (uses.isEmpty()) wrong.add(g.out);
            }
            // Rule 5: OR must feed into XOR and AND (the next-bit's full adder)
            if (g.op.equals("OR")) {
                List<String> uses = inputsTo.getOrDefault(g.out, Collections.emptyList());
                if (uses.size() != 2 || !uses.contains("XOR") || !uses.contains("AND")) {
                    if (!g.out.startsWith("z")) wrong.add(g.out);
                }
            }
        }
        return String.join(",", wrong);
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
