/**
 * Author: KU
 * Description: XORs of subsets of the inserted integers (including the empty subset).
 *  \texttt{add} returns whether the rank increased. \texttt{contains} tests if an XOR can be made.
 * Usage: XorBasis b; b.add(x); auto ans = b.max_xor();
 * Time: O(64) per operation
 */
#pragma once

struct XorBasis {
	using ull = unsigned long long;
	ull b[64]{};
	ull reduce(ull x) const {
		for (int i = 63; i >= 0; --i) x = min(x, x ^ b[i]);
		return x;
	}
	bool add(ull x) {
		x = reduce(x);
		if (!x) return false;
		b[63 - __builtin_clzll(x)] = x;
		return true;
	}
	bool contains(ull x) const { return reduce(x) == 0; }
	ull max_xor() const {
		ull ans = 0;
		for (int i = 63; i >= 0; --i) ans = max(ans, ans ^ b[i]);
		return ans;
	}
};
