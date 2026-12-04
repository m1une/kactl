#include "../utilities/template.h"

#include "../../content/number-theory/Modint.h"
#include "../../content/fps/PolyInterpolate.h"

template<class T>
T eval(const vector<T>& f, T x) {
	T res = 0;
	for (int i = sz(f) - 1; i >= 0; i--) res = res * x + f[i];
	return res;
}

int main() {
	assert(interpolate(vector<mint>{}, vector<mint>{}).empty());
	mt19937 rng(1234567);
	for (int n = 1; n <= 100; n++) {
		vector<mint> expected(n), x(n), y(n);
		for (mint& v : expected) v = int(rng());
		rep(i,0,n) x[i] = i + 1, y[i] = eval(expected, x[i]);
		auto actual = interpolate(x, y);
		rep(i,0,n) assert(actual[i].x == expected[i].x);
	}

	vector<double> expected{2, -3, 5, 1};
	vector<double> x{-2, -1, 0, 1}, y;
	for (double v : x) y.push_back(eval(expected, v));
	auto actual = interpolate(x, y);
	rep(i,0,sz(expected)) assert(abs(actual[i] - expected[i]) < 1e-9);
	cout << "Tests passed!\n";
}
