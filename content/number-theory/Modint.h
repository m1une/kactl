/**
 * Author: miie
 * Date: 2026-10-08
 * Description: Modular arithmetic. Use mint for 998244353
 * or ModInt<P> for another prime P. Invert only nonzero values.
 * Time: $O(1)$ per arithmetic operation, $O(\log b)$ for pow(b) and inv().
 * Status: Unit-tested
 */
#pragma once

constexpr int mod = 998244353;
template<int P> struct ModInt {
	int x;
	ModInt(ll a = 0) : x(int(a % P)) {
		if (x < 0) x += P;
	}
	ModInt operator-() const { return ModInt(x ? P-x : 0); }
	bool operator==(ModInt r) const { return x == r.x; }
	bool operator!=(ModInt r) const { return x != r.x; }
	ModInt& operator+=(ModInt r) {
		if (x >= P-r.x) x -= P-r.x;
		else x += r.x;
		return *this;
	}
	ModInt& operator-=(ModInt r) {
		if ((x -= r.x) < 0) x += P;
		return *this;
	}
	ModInt& operator*=(ModInt r) {
		x = int(1LL*x*r.x % P);
		return *this;
	}
	ModInt& operator/=(ModInt r) { return *this *= r.inv(); }
	friend ModInt operator+(ModInt a, ModInt b) { return a+=b; }
	friend ModInt operator-(ModInt a, ModInt b) { return a-=b; }
	friend ModInt operator*(ModInt a, ModInt b) { return a*=b; }
	friend ModInt operator/(ModInt a, ModInt b) { return a/=b; }
	ModInt inv() const { assert(x); return pow(P-2); }
	ModInt pow(ll b) const {
		ModInt a = *this, c = 1;
		while (b) {
			if (b & 1) c *= a;
			a *= a;
			b >>= 1;
		}
		return c;
	}
};
using mint = ModInt<mod>;
