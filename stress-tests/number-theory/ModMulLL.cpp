#include "../utilities/template.h"
#include "../../content/number-theory/ModMulLL.h"

ull addMod(ull a, ull b, ull m) {
	return a >= m-b ? a-(m-b) : a+b;
}
ull slowMul(ull a, ull b, ull m) {
	ull x = 0;
	a %= m;
	for (; b; b >>= 1, a = addMod(a,a,m))
		if (b&1) x = addMod(x,a,m);
	return x;
}
int main() {
	assert(modmul(ULLONG_MAX-1,ULLONG_MAX-1,ULLONG_MAX) == 1);
	assert(modpow(0,0,1) == 0);
	mt19937_64 rng(41);
	rep(i,0,20000) {
		ull a = rng(), b = rng(), m = rng()|1;
		assert(modmul(a,b,m) == slowMul(a,b,m));
		ull k = rng()%64, want = 1%m;
		rep(j,0,k) want = slowMul(want,a,m);
		assert(modpow(a,k,m) == want);
	}
}
