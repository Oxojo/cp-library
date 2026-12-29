---
title: "Binomial coefficients"
documentation_of: ./combination.hpp
---

## 概要

素数 mod の階乗・逆階乗を前計算し、`C` / `P` / `H` を提供します。
mod はテンプレート引数の modint 型（既定は `mint` = `modint<998244353>`）で指定します。
戻り値もその modint 型です。

## 使い方

```cpp
Combination comb(200000);                        // mint (mod 998244353)
Combination<modint<1000000007>> comb2(200000);   // mod 1000000007

mint x = comb.C(n, k);
mint y = comb.P(n, k);
mint z = comb.H(n, k);                           // nHk
```

## 計算量

- 前計算 O(n)
- クエリ O(1)

## 注意

- `Mint` には `Mint(整数)`・`*`・`inv()` を持つ modint 型を渡します（例: `modint<m>`、`mint`）。
- `Mint` の mod は素数で、`0 <= n <= コンストラクタに渡した n` かつ `n < mod` を満たす必要があります。
- mod が素数でない場合は正しく動きません。
