// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/point_add_range_sum

#include "../../library/structure/FenwickTree.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    FenwickTree<long long> f(n);
    for (int i = 0; i < n; i++) f.apply(i, a[i]);
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            int p;
            long long x;
            cin >> p >> x;
            f.apply(p, x);
        } else {
            int l, r;
            cin >> l >> r;
            r--;
            cout << f.prod(l, r) << "\n";
        }
    }
}
