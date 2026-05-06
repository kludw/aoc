// https://adventofcode.com/2023/day/24
import java.io.*;
import java.nio.file.*;
import java.util.*;

public class Solution {
    static double[][] hails; // each row: px, py, pz, vx, vy, vz

    static void parse(String data) {
        String[] lines = data.split("\n");
        int n = lines.length;
        hails = new double[n][6];
        for (int i = 0; i < n; i++) {
            String[] parts = lines[i].split(" @ ");
            String[] p = parts[0].split(", ");
            String[] v = parts[1].split(", ");
            for (int j = 0; j < 3; j++) {
                hails[i][j] = Double.parseDouble(p[j].trim());
                hails[i][j + 3] = Double.parseDouble(v[j].trim());
            }
        }
    }

    // space: O(N)
    // time:  O(N^2)
    static long p1(String data) {
        parse(data);
        double LO = 200_000_000_000_000.0, HI = 400_000_000_000_000.0;
        long count = 0;
        for (int i = 0; i < hails.length; i++) {
            for (int j = i + 1; j < hails.length; j++) {
                double[] a = hails[i], b = hails[j];
                double det = a[3] * (-b[4]) - a[4] * (-b[3]);
                if (Math.abs(det) < 1e-9) continue;
                double dx = b[0] - a[0], dy = b[1] - a[1];
                double t = (dx * (-b[4]) - dy * (-b[3])) / det;
                double s = (a[3] * dy - a[4] * dx) / det;
                if (t < 0 || s < 0) continue;
                double ix = a[0] + a[3] * t;
                double iy = a[1] + a[4] * t;
                if (ix >= LO && ix <= HI && iy >= LO && iy <= HI) count++;
            }
        }
        return count;
    }

    // Gaussian elimination: solves M*x = b for x. M is 6x7 (last col is b).
    static double[] solve(double[][] m) {
        int n = 6;
        for (int col = 0; col < n; col++) {
            // pivot
            int pivot = col;
            for (int r = col + 1; r < n; r++) if (Math.abs(m[r][col]) > Math.abs(m[pivot][col])) pivot = r;
            double[] tmp = m[col]; m[col] = m[pivot]; m[pivot] = tmp;
            // eliminate
            for (int r = 0; r < n; r++) {
                if (r == col) continue;
                double f = m[r][col] / m[col][col];
                for (int c = col; c <= n; c++) m[r][c] -= f * m[col][c];
            }
        }
        double[] x = new double[n];
        for (int r = 0; r < n; r++) x[r] = m[r][n] / m[r][r];
        return x;
    }

    // Add equation: R × (Vi - Vj) + (Pi - Pj) × U = Pi × Vi - Pj × Vj
    static void addEquations(double[][] mat, int row, double[] Pi, double[] Vi, double[] Pj, double[] Vj) {
        double dvx = Vi[0] - Vj[0], dvy = Vi[1] - Vj[1], dvz = Vi[2] - Vj[2];
        double dpx = Pi[0] - Pj[0], dpy = Pi[1] - Pj[1], dpz = Pi[2] - Pj[2];
        // R × (Vi - Vj) where R = (rx, ry, rz):
        //   x: ry*dvz - rz*dvy
        //   y: rz*dvx - rx*dvz
        //   z: rx*dvy - ry*dvx
        // (Pi - Pj) × U where U = (ux, uy, uz):
        //   x: dpy*uz - dpz*uy
        //   y: dpz*ux - dpx*uz
        //   z: dpx*uy - dpy*ux
        // RHS: (Pi × Vi - Pj × Vj):
        //   x: Pi.y*Vi.z - Pi.z*Vi.y - (Pj.y*Vj.z - Pj.z*Vj.y)
        //   y: Pi.z*Vi.x - Pi.x*Vi.z - (Pj.z*Vj.x - Pj.x*Vj.z)
        //   z: Pi.x*Vi.y - Pi.y*Vi.x - (Pj.x*Vj.y - Pj.y*Vj.x)
        // Variables order: rx, ry, rz, ux, uy, uz

        // Eq for x: 0*rx + dvz*ry + (-dvy)*rz + 0*ux + (-dpz)*uy + dpy*uz = rhs.x
        mat[row][0] = 0; mat[row][1] = dvz; mat[row][2] = -dvy;
        mat[row][3] = 0; mat[row][4] = -dpz; mat[row][5] = dpy;
        mat[row][6] = (Pi[1]*Vi[2] - Pi[2]*Vi[1]) - (Pj[1]*Vj[2] - Pj[2]*Vj[1]);

        // Eq for y: -dvz*rx + 0*ry + dvx*rz + dpz*ux + 0*uy + (-dpx)*uz = rhs.y
        mat[row+1][0] = -dvz; mat[row+1][1] = 0; mat[row+1][2] = dvx;
        mat[row+1][3] = dpz; mat[row+1][4] = 0; mat[row+1][5] = -dpx;
        mat[row+1][6] = (Pi[2]*Vi[0] - Pi[0]*Vi[2]) - (Pj[2]*Vj[0] - Pj[0]*Vj[2]);

        // Eq for z: dvy*rx + (-dvx)*ry + 0*rz + (-dpy)*ux + dpx*uy + 0*uz = rhs.z
        mat[row+2][0] = dvy; mat[row+2][1] = -dvx; mat[row+2][2] = 0;
        mat[row+2][3] = -dpy; mat[row+2][4] = dpx; mat[row+2][5] = 0;
        mat[row+2][6] = (Pi[0]*Vi[1] - Pi[1]*Vi[0]) - (Pj[0]*Vj[1] - Pj[1]*Vj[0]);
    }

    // space: O(1)
    // time:  O(1)
    static long p2(String data) {
        parse(data);
        double[] P0 = Arrays.copyOfRange(hails[0], 0, 3);
        double[] V0 = Arrays.copyOfRange(hails[0], 3, 6);
        double[] P1 = Arrays.copyOfRange(hails[1], 0, 3);
        double[] V1 = Arrays.copyOfRange(hails[1], 3, 6);
        double[] P2 = Arrays.copyOfRange(hails[2], 0, 3);
        double[] V2 = Arrays.copyOfRange(hails[2], 3, 6);
        double[][] mat = new double[6][7];
        addEquations(mat, 0, P0, V0, P1, V1);
        addEquations(mat, 3, P0, V0, P2, V2);
        double[] x = solve(mat);
        return Math.round(x[0] + x[1] + x[2]);
    }

    public static void main(String[] args) throws Exception {
        String data = new String(Files.readAllBytes(Paths.get("input.txt"))).stripTrailing();
        System.out.println("1: " + p1(data));
        System.out.println("2: " + p2(data));
    }
}
