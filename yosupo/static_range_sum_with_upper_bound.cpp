// https://judge.yosupo.jp/problem/static_range_sum_with_upper_bound
#include <bits/stdc++.h>
using namespace std;

#define rep(i,a,b) for (int i=(a); i<(b); i++)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using ll = long long;
template<class T> using vc = vector<T>;

#include "../content/data-structures/WaveletMatrixSum.h"

int main() {
	cin.tie(0)->sync_with_stdio(0);

	int n, q;
	cin >> n >> q;
	vc<ll> a(n);
	for (ll& v : a) cin >> v;
	WaveletMatrixSum<ll, 30> wm(a);
	while (q--) {
		int l, r;
		ll x;
		cin >> l >> r >> x;
		int k = wm.range_freq(l, r, x+1);
		cout << k << ' ' << wm.bottom_k_sum(l, r, k) << '\n';
	}
}
