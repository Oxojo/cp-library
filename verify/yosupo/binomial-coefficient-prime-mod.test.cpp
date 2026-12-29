// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod

#include "../../library/math/combination.hpp"

// Minimal runtime-mod Mint: the problem gives the prime modulus at runtime.
struct dynamic_mint {
    static long long mod;
    long long x;

    dynamic_mint(long long y = 0) : x(y % mod) {
        if (x < 0) x += mod;
    }
    dynamic_mint &operator*=(const dynamic_mint &p) {
        x = x * p.x % mod;
        return *this;
    }
    friend dynamic_mint operator*(dynamic_mint a, const dynamic_mint &b) { return a *= b; }
    dynamic_mint pow(long long n) const {
        dynamic_mint r(1), a = *this;
        for (; n > 0; n >>= 1) {
            if (n & 1) r *= a;
            a *= a;
        }
        return r;
    }
    dynamic_mint inv() const { return pow(mod - 2); }
    long long val() const { return x; }
};
long long dynamic_mint::mod = 1;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    long long m;
    cin >> t >> m;
    dynamic_mint::mod = m;
    int lim = (int)min<long long>(m - 1, 10000000);
    Combination<dynamic_mint> comb(lim);
    while (t--) {
        int n, k;
        cin >> n >> k;
        cout << comb.C(n, k).val() << "\n";
    }
}
