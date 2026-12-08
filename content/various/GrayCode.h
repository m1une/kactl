/**
 * Author: KU
 * Description: Binary Gray code. Consecutive masks differ in bit $\operatorname{ctz}(i)$ at step $i>0$.
 *  To enumerate $n$-bit masks, use $0\le n<63$.
 * Usage: rep(i,0,1LL<<n) { ull g = gray(i); ... }
 */
#pragma once

using ull = unsigned long long;
ull gray(ull i) { return i ^ (i >> 1); }
ull ungray(ull g) {
	for (int s = 1; s < 64; s *= 2) g ^= g >> s;
	return g;
}
