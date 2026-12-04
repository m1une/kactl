/**
 * Author: Simon Lindholm
 * Date: 2019-12-28
 * License: CC0
 * Source: https://github.com/hoke-t/tamu-kactl/blob/master/content/data-structures/MoQueries.h
 * Description: Answer interval or tree path queries by finding an approximate TSP through the queries,
 * and moving from one query to the next by adding/removing points at the ends.
 * The callbacks add/remove an index at the left or right end, and calc returns
 * the answer for the current interval.
 * If values are on tree edges, change \texttt{step} to add/remove the edge
 * $(a, c)$ and remove the initial \texttt{add\_l} call (but keep \texttt{in}).
 * Time: O(N \sqrt Q)
 * Status: stress-tested
 */
#pragma once

template<class AL, class AR, class DL, class DR, class C>
auto mo(vector<pii> Q, AL add_l, AR add_r, DL del_l, DR del_r, C calc,
		int blk = 350) {
	using Ans = decltype(calc());
	int L = 0, R = 0;
	vi s(sz(Q)); vector<Ans> res(sz(Q));
	auto key = [&](pii x) { return pii(x.first/blk,
		x.second ^ -(x.first/blk & 1)); };
	iota(all(s), 0);
	sort(all(s), [&](int s, int t){ return key(Q[s]) < key(Q[t]); });
	for (int qi : s) {
		pii q = Q[qi];
		while (L > q.first) add_l(--L);
		while (R < q.second) add_r(R++);
		while (L < q.first) del_l(L++);
		while (R > q.second) del_r(--R);
		res[qi] = calc();
	}
	return res;
}

template<class AL, class AR, class DL, class DR, class C>
auto moTree(vector<array<int, 2>> Q, vector<vi>& ed,
		AL add_l, AR add_r, DL del_l, DR del_r, C calc,
		int root = 0, int blk = 350) {
	using Ans = decltype(calc());
	int N = sz(ed), pos[2] = {root, root};
	vi s(sz(Q)), I(N), L(N), R(N), in(N), par(N);
	vector<Ans> res(sz(Q));
	add_l(root), in[root] = 1;
	auto dfs = [&](int x, int p, int dep, auto& f) -> void {
		par[x] = p;
		L[x] = N;
		if (dep) I[x] = N++;
		for (int y : ed[x]) if (y != p) f(y, x, !dep, f);
		if (!dep) I[x] = N++;
		R[x] = N;
	};
	dfs(root, -1, 0, dfs);
	auto key = [&](array<int, 2> x) { return pii(I[x[0]] / blk,
		I[x[1]] ^ -(I[x[0]] / blk & 1)); };
	iota(all(s), 0);
	sort(all(s), [&](int s, int t){ return key(Q[s]) < key(Q[t]); });
	for (int qi : s) rep(end,0,2) {
		int &a = pos[end], b = Q[qi][end], i = 0;
		auto step = [&](int c) {
			if (in[c]) {
				if (end) del_r(a); else del_l(a);
				in[a] = 0;
			} else {
				if (end) add_r(c); else add_l(c);
				in[c] = 1;
			}
			a = c;
		};
		while (!(L[b] <= L[a] && R[a] <= R[b]))
			I[i++] = b, b = par[b];
		while (a != b) step(par[a]);
		while (i--) step(I[i]);
		if (end) res[qi] = calc();
	}
	return res;
}
