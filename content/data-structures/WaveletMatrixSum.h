/**
 * Author: miie
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore
 * Description: Wavelet matrix supporting sums of the
 * smallest/largest k values in an index range.
 * Usage: WaveletMatrixSum<int, 30> wm(a);
 * Time: $O(N \cdot lg)$ build, $O(lg)$ per query.
 * Status: stress-tested
 */
#pragma once
#include "WaveletMatrix.h"

template<typename T, int lg = 31>
struct WaveletMatrixSum : WaveletMatrix<T, lg> {
    using WaveletMatrix<T, lg>::bv;
    array<vc<ll>, lg> sums;
    vc<ll> acc;

    WaveletMatrixSum(const vc<T>& a) : acc(sz(a)+1) {
        this->build(a, [&](int h, const vc<T>& v) {
            sums[h].resize(sz(v)+1);
            rep(i, 0, sz(v))
                sums[h][i+1] = sums[h][i]+v[i];
        });
        rep(i, 0, sz(a)) acc[i+1] = acc[i]+a[i];
    }

    ll bottom_k_sum(int l, int r, int k) const {
        ll res = 0;
        for(int h=lg-1; h>=0; h--) {
            auto &b = bv[h];
            int L = b.rank0(l), R = b.rank0(r);
            if(k < R-L) l = L, r = R;
            else {
                res += sums[h][R]-sums[h][L];
                k -= R-L;
                l += b.zeros-L, r += b.zeros-R;
            }
        }
        return res+sums[0][l+k]-sums[0][l];
    }

    ll top_k_sum(int l, int r, int k) const {
        return acc[r]-acc[l]-bottom_k_sum(l,r,r-l-k);
    }
};
