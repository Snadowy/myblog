#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

string ans[100005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k = 0;
    string s, word;
    cin >> n >> s;
    for (int i = 0; i < n; ++i) {
        cin >> word;
        if (word.find(s) != string::npos)
            ans[k++] = word;
    }

    sort(ans, ans + k);
    for (int i = 0; i < k; ++i)
        cout << ans[i] << '\n';
    return 0;
}
