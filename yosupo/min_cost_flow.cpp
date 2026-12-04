// https://atcoder.jp/contests/practice2/tasks/practice2_e
#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for(long long i = (a); i < (b); ++i)
#define sz(x) (int)(x).size()
using ll = long long;
template <typename T> using vc = vector<T>;
using vi = vc<int>;
using vll = vc<ll>;
template <typename T1, typename T2>
bool chmin(T1& a, T2 b) {
	if(a > b) return a = b, true;
	return false;
}

#include "../content/graph/MinCostMaxFlow.h"

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, k;
	cin >> n >> k;
	const ll BIG = 1'000'000'001LL;
	int s = 2*n, t = s+1;
	MCF mcf(t+1);
	vc<vi> edgeId(n, vi(n));
	mcf.addEdge(s, t, 1LL*n*k, BIG);
	rep(i,0,n) mcf.addEdge(s, i, k, 0);
	rep(j,0,n) mcf.addEdge(n+j, t, k, 0);
	rep(i,0,n) rep(j,0,n) {
		ll a;
		cin >> a;
		edgeId[i][j] = mcf.addEdge(i, n+j, 1, BIG-a);
	}
	auto [flow, cost] = mcf.flow(s, t, 1LL*n*k);
	cout << flow*BIG-cost << '\n';
	rep(i,0,n) {
		rep(j,0,n)
			cout << (mcf.g[i][edgeId[i][j]].cap == 0 ? 'X' : '.');
		cout << '\n';
	}
}
