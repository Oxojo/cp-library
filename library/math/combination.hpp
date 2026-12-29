#pragma once

#include "./modint.hpp"

/// @brief Binomial coefficients modulo a prime
///
/// Mint is a modint type such as mint (= modint<998244353>) or
/// modint<1000000007>.  All values are returned as Mint.
///
///   Combination comb(200000);                       // mint
///   Combination<modint<1000000007>> comb2(200000);  // mod 1e9+7
///   Mint x = comb.C(n, k);
///
/// All arguments must satisfy 0 <= n <= the value passed to the constructor
/// (and n < mod for the factorial precomputation to be valid).
template <class Mint = mint>
struct Combination {
    int n;
    vector<Mint> fact_, ifact_;

    explicit Combination(int n_) : n(n_), fact_(n + 1), ifact_(n + 1) {
        fact_[0] = Mint(1);
        for (int i = 1; i <= n; i++) fact_[i] = fact_[i - 1] * Mint(i);
        ifact_[n] = fact_[n].inv();
        for (int i = n; i >= 1; i--) ifact_[i - 1] = ifact_[i] * Mint(i);
    }

    Mint fact(int k) const {
        assert(0 <= k && k <= n);
        return fact_[k];
    }
    Mint ifact(int k) const {
        assert(0 <= k && k <= n);
        return ifact_[k];
    }

    // nCk
    Mint C(int n_, int k) const {
        if (k < 0 || n_ < k) return Mint(0);
        assert(0 <= n_ && n_ <= n);
        return fact_[n_] * ifact_[k] * ifact_[n_ - k];
    }

    // nPk
    Mint P(int n_, int k) const {
        if (k < 0 || n_ < k) return Mint(0);
        assert(0 <= n_ && n_ <= n);
        return fact_[n_] * ifact_[n_ - k];
    }

    // nHk = (n + k - 1)Ck
    Mint H(int n_, int k) const {
        if (n_ == 0 && k == 0) return Mint(1);
        if (n_ <= 0 || k < 0) return Mint(0);
        return C(n_ + k - 1, k);
    }
};
