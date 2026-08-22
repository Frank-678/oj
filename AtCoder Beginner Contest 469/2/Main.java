import java.io.*;
import java.util.*;

public class Main {
    static void solve() {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        String s = sc.next();
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (s.charAt(i) == 'o') continue;
            if (i >= 1 && s.charAt(i - 1) == 'o') continue;
            if (i <= n - 2 && s.charAt(i + 1) == 'o') continue;
            cnt++;
        }
        System.out.println(cnt);
        sc.close();
    }

    public static void main(String args[]) {
        solve();
    }
}