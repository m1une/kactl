#include "../utilities/template.h"

#include "../../content/numerical/BerlekampMassey.h"

using M = ModInt<5>;

template<class F>
void gen(vc<M>& v, int at, F f) {
	if (at == sz(v)) f();
	else {
		rep(i,0,5) {
			v[at] = i;
			gen(v, at+1, f);
		}
	}
}

int main() {
	rep(n,1,5) {
		vc<M> start(n);
		vc<M> coef(n), coef2;
		vc<M> full(2*n);
		gen(start, 0, [&]() {
		gen(coef, 0, [&]() {
			rep(i,0,n) full[i] = start[i];
			rep(i,n,2*n) full[i] = 0;
			rep(i,n,2*n) rep(j,0,n) full[i] += coef[j] * full[i-1-j];
			coef2 = berlekampMassey(full);
// rep(i,0,2*n) cerr << full[i] << ' '; cerr << endl;
// rep(i,0,n) cerr << coef[i] << ' '; cerr << endl;
// rep(i,0,sz(coef2)) cerr << coef2[i] << ' '; cerr << endl;
			if (sz(coef2) == n) assert(coef == coef2);
// rep(i,0,n) cerr << full[i] << ' ';
			rep(i,n,2*n) {
				M x = 0;
				rep(j,0,sz(coef2)) x += coef2[j] * full[i-1-j];
				// cerr << x << ' ';
				assert(x == full[i]);
			}
			// cerr << endl;
// cerr << endl;
		});
		});
	}
	cout<<"Tests passed!"<<endl;
	return 0;
}

int main2() {
	vc<M> v{0, 1, 1, 3, 5, 11};
	auto v2 = berlekampMassey(v);
	for(auto &x: v2) cout << x.x << ' ';
	cout << endl;
	return 0;
}
