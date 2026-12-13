#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

int z[1000005];

// 从 a 的开头删除一段，再与 b 的开头匹配
int solve(string a, string b) {
    int m = a.size();
    string t = b + "#" + a;
    int n = t.size();
    int l = 0, r = 0, ans = 0;

    for (int i = 1; i < n; i++) {
        z[i] = 0;
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && t[z[i]] == t[i + z[i]]) {
            z[i]++;
        }
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }

    for (int d = 1; d < m; d++) {
        ans = max(ans, min(z[m + 1 + d], (m - d) / 2));
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();
    int k = 0;
    while (k < n / 2 && s[k] == s[n - 1 - k]) k++;

    string a = s.substr(k, n - 2 * k);
    string b = a;
    reverse(b.begin(), b.end());
    int ans = k + max(solve(a, b), solve(b, a));
    cout << ans << '\n';
    return 0;
}
