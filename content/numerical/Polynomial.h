/**
 * Author: David Rydh, Per Austrin
 * Date: 2003-03-16
 * Description: Polynomial with coefficients in ascending degree.
 * Use Polynomial<mint> for modular coefficients.
 */
#pragma once

template<class T> struct Polynomial {
	vector<T> a;
	T operator()(T x) const {
		T val = 0;
		for (int i = sz(a); i--;) (val *= x) += a[i];
		return val;
	}
	void diff() {
		rep(i,1,sz(a)) a[i-1] = T(i)*a[i];
		if (!a.empty()) a.pop_back();
	}
	void divroot(T x0) {
		if (a.empty()) return;
		T b = a.back(), c; a.back() = 0;
		for(int i=sz(a)-1; i--;) c = a[i], a[i] = a[i+1]*x0+b, b=c;
		a.pop_back();
	}
};
using Poly = Polynomial<double>;
