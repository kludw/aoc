// https://adventofcode.com/2023/day/20
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static class Module {
        char type; // '%', '&', 'b' (broadcaster), 'o' (output/untyped)
        boolean ffOn = false;
        Map<String, Boolean> conjMem = new HashMap<>();
        List<String> outputs = new ArrayList<>();
    }

    static Map<String, Module> modules;

    static void parse(String data) {
        modules = new HashMap<>();
        for (String line : data.split("\n")) {
            String[] parts = line.split(" -> ");
            String name = parts[0];
            Module m = new Module();
            if (name.equals("broadcaster")) {
                m.type = 'b';
            } else {
                m.type = name.charAt(0);
                name = name.substring(1);
            }
            for (String o : parts[1].split(", ")) m.outputs.add(o);
            modules.put(name, m);
        }
        // Initialize conjunction memories. First add missing dest modules.
        Map<String, Module> toAdd = new HashMap<>();
        for (Map.Entry<String, Module> e : modules.entrySet()) {
            for (String dest : e.getValue().outputs) {
                if (!modules.containsKey(dest) && !toAdd.containsKey(dest)) {
                    Module dm = new Module();
                    dm.type = 'o';
                    toAdd.put(dest, dm);
                }
            }
        }
        modules.putAll(toAdd);
        for (Map.Entry<String, Module> e : modules.entrySet()) {
            for (String dest : e.getValue().outputs) {
                Module dm = modules.get(dest);
                if (dm.type == '&') dm.conjMem.put(e.getKey(), false);
            }
        }
    }

    // space: O(M)
    // time:  O(M * 1000)
    static long p1(String data) {
        parse(data);
        long low = 0, high = 0;
        for (int i = 0; i < 1000; i++) {
            Deque<String[]> q = new ArrayDeque<>();
            q.add(new String[]{"button", "broadcaster", "low"});
            while (!q.isEmpty()) {
                String[] p = q.poll();
                String src = p[0], dst = p[1], pulse = p[2];
                if (pulse.equals("low")) low++; else high++;
                Module m = modules.get(dst);
                if (m == null || m.type == 'o') continue;
                String outPulse = null;
                if (m.type == 'b') outPulse = pulse;
                else if (m.type == '%') {
                    if (pulse.equals("high")) continue;
                    m.ffOn = !m.ffOn;
                    outPulse = m.ffOn ? "high" : "low";
                } else { // &
                    m.conjMem.put(src, pulse.equals("high"));
                    boolean allHigh = true;
                    for (boolean v : m.conjMem.values()) if (!v) { allHigh = false; break; }
                    outPulse = allHigh ? "low" : "high";
                }
                for (String o : m.outputs) q.add(new String[]{dst, o, outPulse});
            }
        }
        return low * high;
    }

    static long gcd(long a, long b) { while (b != 0) { long t = a % b; a = b; b = t; } return a; }

    // space: O(M)
    // time:  O(M * cycle_LCM)
    static long p2(String data) {
        parse(data);
        // Find the conjunction that feeds rx
        String rxParent = null;
        for (Map.Entry<String, Module> e : modules.entrySet()) {
            if (e.getValue().outputs.contains("rx")) { rxParent = e.getKey(); break; }
        }
        if (rxParent == null) return 0;
        // Find cycles of each input to rxParent
        Map<String, Long> cycles = new HashMap<>();
        for (String inp : modules.get(rxParent).conjMem.keySet()) cycles.put(inp, 0L);
        long press = 0;
        while (cycles.containsValue(0L)) {
            press++;
            Deque<String[]> q = new ArrayDeque<>();
            q.add(new String[]{"button", "broadcaster", "low"});
            while (!q.isEmpty()) {
                String[] p = q.poll();
                String src = p[0], dst = p[1], pulse = p[2];
                if (dst.equals(rxParent) && pulse.equals("high") && cycles.get(src) == 0L) {
                    cycles.put(src, press);
                }
                Module m = modules.get(dst);
                if (m == null || m.type == 'o') continue;
                String outPulse = null;
                if (m.type == 'b') outPulse = pulse;
                else if (m.type == '%') {
                    if (pulse.equals("high")) continue;
                    m.ffOn = !m.ffOn;
                    outPulse = m.ffOn ? "high" : "low";
                } else {
                    m.conjMem.put(src, pulse.equals("high"));
                    boolean allHigh = true;
                    for (boolean v : m.conjMem.values()) if (!v) { allHigh = false; break; }
                    outPulse = allHigh ? "low" : "high";
                }
                for (String o : m.outputs) q.add(new String[]{dst, o, outPulse});
            }
        }
        long lcm = 1;
        for (long c : cycles.values()) lcm = lcm / gcd(lcm, c) * c;
        return lcm;
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
