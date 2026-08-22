import java.util.*;

public class Main {

    static void solve() {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        String s = sc.next();

        // 最多有 n 个 x，因此先准备 n 个位置
        int[] xPos = new int[n];

        // 目前已经记住了多少个 x
        int xCount = 0;

        // 找出所有 x 的位置
        for (int i = 0; i < n; i++) {
            if (s.charAt(i) == 'x') {
                xPos[xCount] = i + 1;
                xCount++;
            }
        }

        // 分别回答 k = 1, 2, ..., n
        for (int k = 1; k <= n; k++) {
            if (k <= xCount) {
                System.out.println(xPos[k - 1]);
            } else {
                System.out.println(n);
            }
        }
    }

    public static void main(String[] args) {
        solve();
    }
}