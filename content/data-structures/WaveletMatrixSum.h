/**
 * Author: miie
 * Date: 2026-12-04
 * License: CC0
 * Source: folklore
 * Description: Weighted wavelet matrix.
 * Supports sums of weights ordered by keys.
 * Usage: WaveletMatrixSum<ll, 30> wm(a);
 *        WaveletMatrixSum<ll, 30> wm(a,w);
 * Time: $O(N \cdot lg)$ build, $O(lg)$ per query.
 * For BIT version, replace marked lines and remove const
 * from sum queries. Build: $O(N \cdot lg \log N)$.
 * Update and sum: $O(lg \log N)$.
 */

#pragma once
#include "WaveletMatrix.h"
// BIT: #include "FenwickTree.h"

template<typename T, int lg>
struct WaveletMatrixSum : WaveletMatrix<T, lg> {
    using WaveletMatrix<T, lg>::rank0;
    using WaveletMatrix<T, lg>::mid;
    using WaveletMatrix<T, lg>::next;

    array<vc<T>, lg> sums;
    // BIT: array<fenwick_tree<T>, lg> sums;

    WaveletMatrixSum(const vc<T>& a): WaveletMatrixSum(a,a) {}

    WaveletMatrixSum(const vc<T>& a, vc<T> w) {
        int n = sz(a);
        vc<T> nxt(n);
        this->build(a, [&](int h, const vc<T>&) {
            rep(i,0,n) nxt[next(h,i)] = w[i];
            w.swap(nxt);

            sums[h].resize(n+1); // BIT: sums[h] = fenwick_tree<T>(n);
            rep(i,0,n) sums[h][i+1] = sums[h][i]+w[i]; //BIT: sums[h].add(i,w[i]);
        });
    }

    T bottom_k_sum(int l, int r, int k) const {
        T res = 0;
        for(int h=lg-1; h>=0; h--) {
            int L = rank0(h,l), R = rank0(h,r);
            if(k < R-L) l = L, r = R;
            else {
                res += sums[h][R]-sums[h][L]; // BIT: sums[h].sum(L, R);
                k -= R-L;
                l += mid[h]-L, r += mid[h]-R;
            }
        }
        return res+(sums[0][l+k]-sums[0][l]); // BIT: res+sums[0].sum(l, l+k);
    }

    T top_k_sum(int l, int r, int k) const {
        return bottom_k_sum(l,r,r-l)-bottom_k_sum(l,r,r-l-k);
    }

    T range_sum(int l, int r, T lo, T hi) const {
        int L = this->range_freq(l,r,lo);
        int R = this->range_freq(l,r,hi);
        return bottom_k_sum(l,r,R)-bottom_k_sum(l,r,L);
    }

    /*
	BIT:
    void add(int i, T x) {
        for(int h=lg-1; h>=0; h--) {
            i = next(h,i);
            sums[h].add(i,x);
        }
    }
    */
};
