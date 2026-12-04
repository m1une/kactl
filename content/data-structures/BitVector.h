/**
 * Author: miie
 * Date: 2026-12-04
 * License: CC0
 * Source: folklore
 * Description: Bit vector supporting prefix rank queries. Set all bits before
 * calling build(). rank0(i) returns the number of zeros in $[0, i)$.
 * Time: $O(N / 64)$ build, $O(1)$ set and query.
 * Usage: BitVector bv(n); bv.set(i); bv.build();
 */
#pragma once

struct BitVector {
    vc<uint64_t> b;
    vc<int> s;

    BitVector(int n = 0): b(n/64+1), s(sz(b)) {}
    void set(int i) { b[i/64] |= 1ULL<<(i%64); }
    void build() {
        rep(i,1,sz(b)) s[i] = s[i-1]+__builtin_popcountll(b[i-1]);
    }
    int rank0(int i) const {
        return i-s[i/64]-__builtin_popcountll(
            b[i/64]&((1ULL<<(i%64))-1));
    }
};
