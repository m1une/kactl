/**
 * Author: chilli, Ramchandra Apte, Noam527, Simon Lindholm
 * Date: 2019-04-24
 * License: CC0
 * Source: https://github.com/RamchandraApte/OmniTemplate/blob/master/src/number_theory/modulo.hpp
 * Description: Modular multiplication and exponentiation
 * for unsigned 64-bit integers. The modulus must be positive.
 * Time: O(1) for modmul, O(\log b) for modpow
 */
#pragma once

using ull = unsigned long long;
ull modmul(ull a, ull b, ull m) { return ull((__uint128_t)a*b%m); }
ull modpow(ull b, ull e, ull m) {
	ull a = 1%m;
	for (; e; e /= 2, b = modmul(b,b,m))
		if (e&1) a = modmul(a,b,m);
	return a;
}
