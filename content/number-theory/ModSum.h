/**
 * Author: Simon Lindholm
 * Date: 2015-06-23
 * License: CC0
 * Source: own work
 * Description: Sums of mod'ed arithmetic progressions.
 *
 * \texttt{modsum(to, c, k, m)} = $\sum_{i=0}^{\mathrm{to}-1}{(ki+c) \% m}$.
 * \texttt{divsum} is similar but for floored division.
 * Time: $\log(m)$, with a large constant.
 * Status: Tested for all |k|,|c|,to,m <= 50, and on kattis:aladin
 */
#pragma once

#include "FloorSum.h"

ull divsum(ull to, ull c, ull k, ull m) {
	return floor_sum(to, m, k, c);
}

ll modsum(ull to, ll c, ll k, ll m) {
	c %= m; if (c < 0) c += m;
	k %= m; if (k < 0) k += m;
	return to * c + k * sumsq(to) - m * divsum(to, c, k, m);
}
