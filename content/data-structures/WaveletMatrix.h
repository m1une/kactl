/**
 * Author: miie
 * Date: 2026-12-03
 * License: CC0
 * Source: folklore
 * Description: Wavelet matrix for a static array of non-negative integers.
 * Supports access, order statistics and frequency queries.
 * Ranges are half-open and order statistics are 0-indexed.
 * Usage: WaveletMatrix<int, 30> wm(a);
 * Time: $O(N \cdot lg)$ build, $O(lg)$ per query.
 * Status: stress-tested
 */
#pragma once

struct bit_vector {
	static constexpr int B = 64;
    vc<uint64_t> b;
    vc<int> s;
    int zeros;

    bit_vector(int n = 0)
        : b(n/B+1), s(b.size()), zeros(n) {}

    bool get(int i) const {
        return b[i/B] >> (i%B) & 1;
    }

    void set(int i) {
        b[i/B] |= 1ULL << (i%B);
    }

    int rank1(int i) const {
        return s[i/B] + __builtin_popcountll(b[i/B] & ((1ULL << (i%B))-1));
    }

    int rank0(int i) const { return i-rank1(i); }

    void build(int n) {
		rep(i, 1, sz(b)) {
            s[i] = s[i-1]+__builtin_popcountll(b[i-1]);
		}
        zeros = rank0(n);
    }
};

template<typename T, int lg>
struct WaveletMatrix {
protected:
    array<bit_vector, lg> bv;

    WaveletMatrix() = default;

    template<typename F>
    void build(vc<T> a, F f) {
        int n = sz(a);
        vc<T> nxt(n);
        for(int h=lg-1; h>=0; h--) {
            auto &b = bv[h];
            b = bit_vector(n);
            rep(i, 0, n) {
                if(a[i] >> h & 1) b.set(i);
			}
            b.build(n);

            int p = 0, q = b.zeros;
            rep(i, 0, n) {
                nxt[b.get(i) ? q++ : p++] = a[i];
			}
			swap(a, nxt);
            f(h, a);
        }
    }

public:
    WaveletMatrix(const vc<T>& a) {
        build(a, [](int, const vc<T>&){});
    }

    T access(int k) const {
        T res = 0;
        for(int h=lg-1; h>=0; h--) {
            auto &b = bv[h];
            if(b.get(k)) {
                res |= T(1) << h;
                k = b.zeros+b.rank1(k);
            }
			else k = b.rank0(k);
        }
        return res;
    }

    T kth_smallest(int l, int r, int k) const {
        T res = 0;
        for(int h=lg-1; h>=0; h--) {
            auto &b = bv[h];
            int L = b.rank0(l), R = b.rank0(r);
            if(k < R-L) l = L, r = R;
            else {
                k -= R-L;
                res |= T(1) << h;
                l += b.zeros-L, r += b.zeros-R;
            }
        }
        return res;
    }

    T kth_largest(int l, int r, int k) const {
        return kth_smallest(l,r,r-l-k-1);
    }

    int range_freq(int l, int r, T upper) const {
        if(upper <= 0) return 0;
        if((upper >> (lg-1)) > 1) return r-l;
        int res = 0;
        for(int h=lg-1; h>=0; h--) {
            auto &b = bv[h];
            int L = b.rank0(l), R = b.rank0(r);
            if(upper >> h & 1) {
                res += R-L;
                l += b.zeros-L, r += b.zeros-R;
            }
			else l = L, r = R;
        }
        return res;
    }

    int range_freq(int l, int r, T lo, T hi) const {
        return range_freq(l,r,hi)-range_freq(l,r,lo);
    }
};
