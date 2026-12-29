// competitive-verifier: STANDALONE

#include "../../library/math/combination.hpp"

#define CHECK(x)                                                          \
    do {                                                                  \
        if (!(x)) {                                                       \
            cerr << "FAILED: " #x << " (line " << __LINE__ << ")" << endl; \
            return 1;                                                     \
        }                                                                 \
    } while (0)

namespace {
// Pascal's triangle modulo mod
long long pascal(int n, int k, long long mod) {
    if (k < 0 || n < k) return 0;
    vector<vector<long long>> c(n + 1, vector<long long>(n + 1, 0));
    c[0][0] = 1;
    for (int i = 1; i <= n; i++) {
        c[i][0] = 1;
        for (int j = 1; j <= i; j++) c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % mod;
    }
    return c[n][k];
}

template <class Mint>
int test(int N, long long mod) {
    Combination<Mint> comb(N);
    for (int n = 0; n <= N; n++) {
        for (int k = 0; k <= n + 3; k++) {
            CHECK(comb.C(n, k).val() == pascal(n, k, mod));
        }
        long long f = 1;
        for (int k = 0; k <= n; k++) {
            if (k > 0) f = f * k % mod;
            CHECK(comb.P(n, k).val() == comb.C(n, k).val() * f % mod);
        }
    }
    // nHk = (n + k - 1)Ck
    for (int n = 1; n <= N; n++) {
        for (int k = 0; n + k - 1 <= N; k++) {
            CHECK(comb.H(n, k).val() == comb.C(n + k - 1, k).val());
        }
    }
    CHECK(comb.H(0, 0).val() == 1 % mod);
    CHECK(comb.H(0, 1).val() == 0);
    return 0;
}
}  // namespace

int main() {
    // n must stay below mod for the factorial precomputation to be valid
    if (test<mint>(60, 998244353)) return 1;
    if (test<modint<1000000007>>(60, 1000000007)) return 1;
    if (test<modint<2>>(1, 2)) return 1;
    if (test<modint<3>>(2, 3)) return 1;

    // default template argument (mint) via CTAD
    Combination comb(10);
    CHECK(comb.C(5, 2).val() == 10);
    return 0;
}
