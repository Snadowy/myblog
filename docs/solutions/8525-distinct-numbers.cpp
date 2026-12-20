#include <iostream>
#include <unordered_set>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        unordered_set<int> seen;
        seen.reserve(n);

        for (int i = 1; i <= n; ++i) {
            int x;
            cin >> x;
            if (seen.insert(x).second) {
                if (seen.size() > 1)
                    cout << ' ';
                cout << x;
            }
        }
        cout << '\n';
    }
    return 0;
}
