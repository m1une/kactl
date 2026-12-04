// https://judge.yosupo.jp/problem/bipartitematching
#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for(long long i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
template <typename T> using vc = vector<T>;

#include "../content/graph/Dinic.h"

struct InputEdge { int u, v, id; };

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int l, r, m;
	cin >> l >> r >> m;
	int source = l+r, sink = source+1;
	Dinic mf(sink+1);
	rep(u,0,l) mf.addEdge(source, u, 1);
	rep(v,0,r) mf.addEdge(l+v, sink, 1);
	vc<InputEdge> edges;
	rep(i,0,m) {
		int u, v;
		cin >> u >> v;
		edges.push_back({u, v, mf.addEdge(u, l+v, 1)});
	}
	cout << mf.flow(source, sink) << '\n';
	for(auto [u, v, id] : edges) {
		auto [from, index] = mf.pos[id];
		if(mf.g[from][index].cap == 0) cout << u << ' ' << v << '\n';
	}
}
