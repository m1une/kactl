/**
 * Author: Simon Lindholm
 * License: CC0
 * Source: ModSum.h
 * Description: $\sum_{i=0}^{n-1}\lfloor (ai+b)/m\rfloor$ modulo $2^{64}$.
 *  Requires $n,a,b\geq 0$ and $m>0$.
 * Usage: auto ans = floor_sum(n, m, a, b);
 * Time: O(\log(m+1))
 */
#pragma once

using ull = unsigned long long;
ull sumsq(ull n) { return n / 2 * ((n-1) | 1); } // n*(n-1)/2

ull floor_sum(ull n, ull m, ull a, ull b) {
	ull ans = a / m * sumsq(n) + b / m * n;
	a %= m; b %= m;
	if (!a) return ans;
	ull y = ull(((__uint128_t)n * a + b) / m);
	return ans + (n-1) * y - floor_sum(y, a, m, m-1-b);
}
