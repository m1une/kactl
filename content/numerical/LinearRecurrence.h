/**
 * Author: Lucian Bicsi
 * Date: 2018-02-14
 * License: CC0
 * Source: Chinese material
 * Description: Generates the $k$'th term of an $n$-order
 * linear recurrence $S[i] = \sum_j S[i-j-1]tr[j]$,
 * given $S[0 \ldots \ge n-1]$ and $tr[0 \ldots n-1]$.
 * Faster than matrix multiplication.
 * Useful together with Berlekamp--Massey.
 * Usage: linearRec({0, 1}, {1, 1}, k) // k'th Fibonacci number
 * Time: O(n^2 \log k)
 * Status: bruteforce-tested mod 5 for n <= 5
 */
#pragma once

#include "../number-theory/Modint.h"

template<class M = mint>
M linearRec(const vc<M>& S, const vc<M>& tr, ll k) {
	if (k < sz(S)) return S[k];
	int n = sz(tr);
	if (!n) return 0;

	auto combine = [&](const vc<M>& a, const vc<M>& b) {
		vc<M> res(2*n-1);
		rep(i,0,n) rep(j,0,n) res[i+j] += a[i]*b[j];
		for (int i = 2*n-2; i >= n; --i) rep(j,0,n)
			res[i-1-j] += res[i]*tr[j];
		res.resize(n);
		return res;
	};

	vc<M> pol(n), e(n);
	pol[0] = 1;
	if (n == 1) e[0] = tr[0];
	else e[1] = 1;

	for (; k; k /= 2) {
		if (k % 2) pol = combine(pol, e);
		e = combine(e, e);
	}

	M res = 0;
	rep(i,0,n) res += pol[i]*S[i];
	return res;
}
