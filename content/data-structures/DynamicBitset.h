/**
 * Author: Codex
 * Date: 2026-12-08
 * License: CC0
 * Source: folklore
 * Description: Runtime-sized bitset. Bitwise operands must have equal size.
 * Shifts take nonnegative counts and discard bits outside the current size.
 * Usage: DynamicBitset dp(n+1); dp.set(0); dp |= dp << w;
 * Time: $O(1)$ per bit, $O(1+N/64)$ per bitwise operation, shift or count.
 * Status: stress-tested
 */
#pragma once

struct DynamicBitset {
	using Word = unsigned long long;
	int n = 0;
	vector<Word> b;
	explicit DynamicBitset(int n) { resize(n); }
	void trim() { if (n%64) b.back() &= (1ULL<<(n%64))-1; }
	void resize(int m) { b.resize((m+63LL)/64); n = m; trim(); }
	bool operator[](int i) const { return (b[i/64]>>(i%64))&1; }
	void set(int i, bool on = true) {
		Word mask = 1ULL<<(i%64);
		if (on) b[i/64] |= mask;
		else b[i/64] &= ~mask;
	}
	int count() const {
		int ans = 0;
		for (Word x : b) ans += __builtin_popcountll(x);
		return ans;
	}
	DynamicBitset& operator|=(const DynamicBitset& o) {
		rep(i,0,sz(b)) b[i] |= o.b[i];
		return *this;
	}
	DynamicBitset& operator&=(const DynamicBitset& o) {
		rep(i,0,sz(b)) b[i] &= o.b[i];
		return *this;
	}
	DynamicBitset& operator^=(const DynamicBitset& o) {
		rep(i,0,sz(b)) b[i] ^= o.b[i];
		return *this;
	}
	DynamicBitset& operator<<=(int k) {
		int q = k/64, r = k%64;
		for (int i = sz(b)-1; i >= 0; --i) {
			Word x = i >= q ? b[i-q]<<r : 0;
			if (r && i > q) x |= b[i-q-1]>>(64-r);
			b[i] = x;
		}
		trim();
		return *this;
	}
	DynamicBitset& operator>>=(int k) {
		int q = k/64, r = k%64;
		for (int i = 0; i < sz(b); ++i) {
			Word x = i+q < sz(b) ? b[i+q]>>r : 0;
			if (r && i+q+1 < sz(b)) x |= b[i+q+1]<<(64-r);
			b[i] = x;
		}
		return *this;
	}
	DynamicBitset operator<<(int k) const { auto x = *this; x <<= k; return x; }
	DynamicBitset operator>>(int k) const { auto x = *this; x >>= k; return x; }
};
