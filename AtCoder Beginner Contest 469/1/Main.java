import java.io.*;
import java.util.*;

public class Main {
    static void solve() {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int k = sc.nextInt();
        System.out.println(n-k+1);
        sc.close();
    }

    public static void main(String args[]) {
        solve();
    }
}