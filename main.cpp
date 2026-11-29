#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);
    int n; cin >> n;
    vector<int> a(n); for (int i = 0; i < n; i++) cin >> a[i];
    vector<int> vals(a);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    int m = vals.size();
    vector<int> tree(m + 1, 0);
    int max_with_bit[31] = { 0 };
    bool nosol = false;
    long long ans = 0;
    for (int i = 0; i < n; i++) {
        if (nosol) {
            cout << "-1 "; continue;
        }
        for (int b = 0; b <= 30; b++) {
            if (a[i] & (1 << b)) {
                if (max_with_bit[b] > a[i]) {
                    nosol = true; break;
                }
                else max_with_bit[b] = a[i];
            }
        }
        if (nosol) {
            cout << "-1 "; continue;
        }
        int rang = 1 + lower_bound(vals.begin(), vals.end(), a[i]) - vals.begin();
        int fenwick_sum = 0;
        for (int j = rang; j > 0; j -= j & -j) {
            fenwick_sum += tree[j];
        }
        ans += i - fenwick_sum;
        for (int j = rang; j <= m; j += j & -j) {
            tree[j] += 1;
        }
        cout << ans << ' ';
    }
    cout << '\n';
    return 0;
}