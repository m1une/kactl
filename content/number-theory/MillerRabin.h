/**
 * Author: chilli, c1729, Simon Lindholm
 * Date: 2019-03-28
 * License: CC0
 * Source: Wikipedia, https://miller-rabin.appspot.com/
 * Description: Deterministic Miller-Rabin for unsigned 64-bit integers.
 * Time: O(\log n)
 */
#pragma once

#include "ModMulLL.h"
bool isPrime(ull n) {
	if (n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;
	int s = __builtin_ctzll(n-1);
	for (ull a : {2ULL,325ULL,9375ULL,28178ULL,450775ULL,
	              9780504ULL,1795265022ULL}) {
		if (!(a%n)) continue;
		ull x = modpow(a, n>>s, n);
		if (x == 1) continue;
		for (int i = 1; i < s && x != n-1; ++i)
			x = modmul(x,x,n);
		if (x != n-1) return false;
	}
	return true;
}
