#include <bits/stdc++.h>
using namespace std;

// https://atcoder.jp/contests/practice2/tasks/practice2_j

template <typename T> using vc = vector<T>;

int op(int a, int b) { return max(a, b); }
int e() { return -1; }

#include "../content/data-structures/SegmentTree.h"

int main() {
	cin.tie(0)->sync_with_stdio(0);

	int N, Q;
	cin >> N >> Q;
	SegTree<int, op, e> seg(N), rev(N);
	for(int i = 0, a; i < N; i++) {
		cin >> a;
		seg.set(i, a);
		rev.set(N-i-1, a);
	}
	while(Q--) {
		int t, x, v;
		cin >> t >> x >> v;
		if(t == 1) {
			seg.set(x-1, v);
			rev.set(N-x, v);
		} else if(t == 2) {
			cout << seg.prod(x-1, v) << '\n';
		} else {
			auto f = [&](int mx) { return mx < v; };
			int ans = seg.maxRight(x-1, f) + 1;
			int l = rev.minLeft(N-x+1, f);
			int revAns = rev.prod(0, N-x+1) < v ? N+1 : N-l+1;
			assert(ans == revAns);
			cout << ans << '\n';
		}
	}
}
