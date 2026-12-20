#include <iostream>
#include <unordered_map>
using namespace std;

int dp[200005], pre[200005], pos[200005];
unordered_map<int, int> best;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, last = 0;
    cin >> n;
    best.reserve(2 * n);
    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        pre[i] = best[x - 1];
        dp[i] = dp[pre[i]] + 1;
        if (dp[i] >= dp[best[x]])  // 同一个值的最优长度相同时，保留较晚的下标
            best[x] = i;
        if (dp[i] > dp[last])  // 全局最长长度相同时，保留最早的结尾
            last = i;
    }

    int ans = dp[last];
    for (int i = ans; i >= 1; --i) {
        pos[i] = last;
        last = pre[last];
    }

    cout << ans << '\n';
    for (int i = 1; i <= ans; ++i) {
        if (i > 1)
            cout << ' ';
        cout << pos[i];
    }
    cout << '\n';
    return 0;
}
