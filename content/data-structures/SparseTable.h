/**
 * Author: Johan Sannemo, pajenegod
 * Date: 2015-02-06
 * License: CC0
 * Source: Folklore
 * Description: Computes range queries in constant time for an associative,
 * idempotent operation, such as min, max, or gcd.
 * Usage:
 *  int op(int a, int b) { return min(a, b); }
 *  SparseTable<int, op> st(values);
 *  st.query(inclusive, exclusive);
 * Time: $O(|V| \log |V|)$ construction and $O(1)$ per query.
 * Status: stress-tested
 */
#pragma once

template<class T, auto op>
struct SparseTable {
	vector<vector<T>> jmp;
	SparseTable(const vector<T>& V) : jmp(1, V) {
		for (int pw = 1, k = 1; pw * 2 <= sz(V); pw *= 2, ++k) {
			jmp.emplace_back(sz(V) - pw * 2 + 1);
			rep(j, 0, sz(jmp[k])) { jmp[k][j] = op(jmp[k - 1][j], jmp[k - 1][j + pw]); }
		}
	}
	T query(int l, int r) const {
		assert(0 <= l && l < r && r <= sz(jmp[0]));
		int dep = 31 - __builtin_clz(r - l);
		return op(jmp[dep][l], jmp[dep][r - (1 << dep)]);
	}
};
