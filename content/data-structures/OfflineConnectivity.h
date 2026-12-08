/**
 * Author: KU
 * Description: Register each edge's active interval $[l,r)$ in $[0,q)$.
 * Calls \texttt{answer(t,uf)} in time order with the current components.
 * Usage: OfflineConnectivity dc(q); dc.add(l,r,u,v);
 * dc.run(n, [\&](int t, auto\& uf) { ... });
 * Time: O(n + q + K\log(q+1)\log(n+1)) for K intervals, plus callbacks.
 */
#pragma once
#include "UnionFindRollback.h"

struct OfflineConnectivity {
	int q, base = 1;
	vector<vector<pii>> seg;
	OfflineConnectivity(int q) : q(q) {
		while (base < q) base *= 2;
		seg.resize(2*base);
	}
	void add(int l, int r, int u, int v) {
		for (l += base, r += base; l < r; l >>= 1, r >>= 1) {
			if (l&1) seg[l++].emplace_back(u,v);
			if (r&1) seg[--r].emplace_back(u,v);
		}
	}
	template<class F> void run(int n, F answer) const {
		RollbackUF uf(n);
		auto dfs = [&](auto&& self, int k) -> void {
			if (k >= base+q) return;
			int t = uf.time();
			for (auto [u,v] : seg[k]) uf.merge(u,v);
			if (k >= base) answer(k-base,uf);
			else { self(self,2*k); self(self,2*k+1); }
			uf.rollback(t);
		};
		dfs(dfs,1);
	}
};
