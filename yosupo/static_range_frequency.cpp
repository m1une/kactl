// https://judge.yosupo.jp/problem/static_range_frequency
#include <bits/stdc++.h>
using namespace std;

#define rep(i,a,b) for (int i=(a); i<(b); i++)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
template<class T> using vc = vector<T>;

#include "../content/data-structures/WaveletMatrix.h"

int main() {
	cin.tie(0)->sync_with_stdio(0);

	int n, q;
	cin >> n >> q;
	vc<int> a(n);
	for (int& x : a) cin >> x;
	WaveletMatrix<int, 30> wm(a);
	while (q--) {
		int l, r, x;
		cin >> l >> r >> x;
		cout << wm.range_freq(l, r, x, x+1) << '\n';
	}
}
