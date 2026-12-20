#include <iostream>
#include <map>
using namespace std;

int a[200005];
map<int, int> f;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, ans = 0, last = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        int x = a[i];
        int len = f[x - 1] + 1;
        f[x] = len;
        if (len > ans) {
            ans = len;
            last = x;
        }
    }

    cout << ans << '\n';
    int need = last - ans + 1;
    for (int i = 1; i <= n && need <= last; ++i) {
        if (a[i] == need) {
            cout << i << (need == last ? '\n' : ' ');
            ++need;
        }
    }
    return 0;
}
