/**
 * Author: chilli, c1729, Simon Lindholm
 * Date: 2019-03-28
 * License: CC0
 * Source: Wikipedia, https://miller-rabin.appspot.com/
 * Description: Deterministic Miller-Rabin primality test.
 * Guaranteed to work for numbers up to $7 \cdot 10^{18}$; for larger numbers, use Python and extend A randomly.
 * Time: 7 times the complexity of $a^b \mod c$.
 * Status: Stress-tested
 */
#pragma once

typedef unsigned long long ull;
bool isPrime(ull n) {
	if (n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;
	auto powmod = [&](ull b, ull e) {
		ull ans = 1;
		for (; e; e /= 2) {
			if (e & 1) {
				ll ret = ans * b - n * ull(1.L / n * ans * b);
				ans = ret + n * (ret < 0) - n * (ret >= (ll)n);
			}
			ll ret = b * b - n * ull(1.L / n * b * b);
			b = ret + n * (ret < 0) - n * (ret >= (ll)n);
		}
		return ans;
	};
	ull A[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022},
	    s = __builtin_ctzll(n-1), d = n >> s;
	for (ull a : A) {   // ^ count trailing zeroes
		ull p = powmod(a%n, d), i = s;
		while (p != 1 && p != n - 1 && a % n && i--) {
			ll ret = p * p - n * ull(1.L / n * p * p);
			p = ret + n * (ret < 0) - n * (ret >= (ll)n);
		}
		if (p != n-1 && i != s) return 0;
	}
	return 1;
}
