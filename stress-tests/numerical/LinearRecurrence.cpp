#include "../utilities/template.h"

#include "../../content/numerical/LinearRecurrence.h"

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
		vc<M> coef(n);
		int size = 10*n + 3;
		vc<M> full(size);
		gen(start,0,[&]() {
			gen(coef,0,[&]() {
				for(auto &x:full) x = 0;
				rep(i,0,n) full[i] = start[i];
				rep(i,n,size) rep(j,0,n) full[i] += coef[j] * full[i-1-j];
	// rep(i,0,size) cerr << full[i] << ' '; cerr << endl;
	// rep(i,0,n) cerr << coef[i] << ' '; cerr << endl;
	// LinearRec lr(start, coef);
	// rep(i,0,size) { cerr << lr.Get(i) << ' '; } cerr << endl;
				rep(i,0,size) {
					auto v = linearRec(start, coef, i);
	// cerr << v << ' ';
					assert(v == full[i]);
				}
	// cerr << endl;
	// cerr << endl;
			});
		});
	}
	cout<<"Tests passed!"<<endl;
}
