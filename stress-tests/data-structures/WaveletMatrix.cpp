#include "../utilities/template.h"

#include "../../content/data-structures/WaveletMatrixSum.h"

template<int lg>
void check(const vi& a) {
	WaveletMatrix<int, lg> wm(a);
	vc<ll> b(all(a));
	WaveletMatrixSum<ll, lg> wms(b);
	const int limit = 1 << lg;

	rep(l,0,sz(a)+1) rep(r,l,sz(a)+1) {
		vi v(a.begin()+l, a.begin()+r);
		sort(all(v));
		rep(k,0,sz(v)) {
			assert(wm.kth_smallest(l, r, k) == v[k]);
			assert(wm.kth_largest(l, r, k) == v[sz(v)-k-1]);
		}

		rep(upper,-1,limit+2) {
			int expected = int(lower_bound(all(v), upper)-v.begin());
			assert(wm.range_freq(l, r, upper) == expected);
		}
		rep(lo,-1,limit+2) {
			int hi = min(limit+1, lo+3);
			int expected = int(lower_bound(all(v), hi)-
				lower_bound(all(v), lo));
			assert(wm.range_freq(l, r, lo, hi) == expected);
		}

		ll total = accumulate(all(v), 0LL);
		ll bottom = 0;
		rep(k,0,sz(v)+1) {
			assert(wms.bottom_k_sum(l, r, k) == bottom);
			assert(wms.top_k_sum(l, r, sz(v)-k) == total-bottom);
			if (k < sz(v)) bottom += v[k];
		}
	}
}

int main() {
	check<6>({});
	check<6>({0, 63, 1, 62, 0, 63});
	vi boundary(130);
	rep(i,0,sz(boundary)) boundary[i] = i*37%64;
	check<6>(boundary);

	mt19937 rng(123456789);
	rep(it,0,300) {
		int n = int(rng()%80);
		vi a(n);
		for (int& x : a) x = int(rng()%64);
		check<6>(a);
	}

	vector<uint64_t> large = {
		0, 1, uint64_t(1) << 63, numeric_limits<uint64_t>::max()
	};
	WaveletMatrix<uint64_t, 64> wm(large);
	sort(all(large));
	rep(k,0,sz(large)) assert(wm.kth_smallest(0, sz(large), k) == large[k]);
	assert(wm.range_freq(0, sz(large), uint64_t(1) << 63) == 2);
	assert(wm.range_freq(0, sz(large), numeric_limits<uint64_t>::max()) == 3);

	vc<ll> bigSum = {1000000000, 1000000000, 1000000000};
	WaveletMatrixSum<ll, 30> sum(bigSum);
	assert(sum.bottom_k_sum(0, 3, 3) == 3000000000LL);
	assert(sum.top_k_sum(0, 3, 3) == 3000000000LL);

	cout << "Tests passed!" << endl;
}
