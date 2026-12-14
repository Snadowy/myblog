#include <iostream>
#include <string>
using namespace std;

// 模式串长度 1 <= m <= 1000000，下标从 0 开始
int nxt[1000005];

int countMatches(const string &s, const string &t) {
    int n = (int)s.size(), m = (int)t.size();
    nxt[0] = 0;
    for (int i = 1, j = 0; i < m; ++i) {
        while (j > 0 && t[i] != t[j])
            j = nxt[j - 1];
        if (t[i] == t[j]) ++j;
        nxt[i] = j;
    }

    int ans = 0;
    for (int i = 0, j = 0; i < n; ++i) {
        while (j > 0 && s[i] != t[j])
            j = nxt[j - 1];
        if (s[i] == t[j]) ++j;
        if (j == m) {
            ++ans;
            j = 0;  // 这一段已选，从下一个字符重新匹配
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    cout << countMatches(s, t) << '\n';
    return 0;
}
