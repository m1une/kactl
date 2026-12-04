/**
 * Author: miie
 * Date: 2026-12-04
 * License: CC0
 * Source: folklore
 * Description: Wavelet matrix for non-negative integers.
 * Ranges are half-open and order statistics are 0-indexed.
 * Usage: WaveletMatrix<int, 30> wm(a);
 * Time: $O(N \cdot lg)$ build, $O(lg)$ per query.
 */
#pragma once
// #include "BitVector.h"

template<typename T, int lg>
struct WaveletMatrix {
    array<vc<int>, lg> s;
    // array<BitVector, lg> s;
    int mid[lg];

    int rank0(int h, int i) const { return s[h][i]; } // BV: s[h].rank0(i);

    int next(int h, int i) const {
        int L = rank0(h,i);
        return rank0(h,i+1)>L ? L : i+mid[h]-L;
    }

    WaveletMatrix() = default;
    WaveletMatrix(vc<T> a) { build(a, [](int, auto&){}); }

    template<typename F>
    void build(vc<T> a, F f) {
        int n = sz(a);
        vc<T> nxt(n);
        for(int h=lg-1; h>=0; h--) {
            s[h].assign(n+1,0); // BV: s[h] = BitVector(n);
            rep(i,0,n) s[h][i+1] = s[h][i]+(!(a[i]>>h&1)); // BV: if(a[i]>>h&1) s[h].set(i);
            // BV: s[h].build();

            mid[h] = rank0(h,n);
            rep(i,0,n) nxt[next(h,i)] = a[i];
            a.swap(nxt);
            f(h,a);
        }
    }

    T kth_smallest(int l, int r, int k) const {
        T res = 0;
        for(int h=lg-1; h>=0; h--) {
            int L = rank0(h,l), R = rank0(h,r);
            if(k < R-L) l = L, r = R;
            else {
                k -= R-L, res |= T(1)<<h;
                l += mid[h]-L, r += mid[h]-R;
            }
        }
        return res;
    }
    T kth_largest(int l, int r, int k) const { return kth_smallest(l,r,r-l-k-1); }

    int range_freq(int l, int r, T x) const {
        if(x <= 0) return 0;
        if((x>>(lg-1)) > 1) return r-l;
        int res = 0;
        for(int h=lg-1; h>=0; h--) {
            int L = rank0(h,l), R = rank0(h,r);
            if(x>>h&1) {
                res += R-L;
                l += mid[h]-L, r += mid[h]-R;
            } else l = L, r = R;
        }
        return res;
    }
    int range_freq(int l, int r, T lo, T hi) const { return range_freq(l,r,hi)-range_freq(l,r,lo); }
};
