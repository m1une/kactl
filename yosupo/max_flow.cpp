// https://atcoder.jp/contests/practice2/tasks/practice2_d
#include <bits/stdc++.h>
using namespace std;

#define rep(i, a, b) for(long long i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
template <typename T> using vc = vector<T>;

#include "../content/graph/Dinic.h"

struct MatchEdge { int u, v, id; };

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m;
	cin >> n >> m;
	vc<string> a(n);
	for(auto& s : a) cin >> s;
	int source = n*m, sink = source+1;
	Dinic mf(sink+1);
	vc<MatchEdge> edges;
	int dr[] = {-1, 0, 1, 0};
	int dc[] = {0, 1, 0, -1};
	rep(r,0,n) rep(c,0,m) if(a[r][c] == '.') {
		int u = r*m+c;
		if((r+c)%2 == 0) {
			mf.addEdge(source, u, 1);
			rep(k,0,4) {
				int nr = r+dr[k], nc = c+dc[k];
				if(0 <= nr && nr < n && 0 <= nc && nc < m && a[nr][nc] == '.') {
					int v = nr*m+nc;
					edges.push_back({u, v, mf.addEdge(u, v, 1)});
				}
			}
		} else mf.addEdge(u, sink, 1);
	}
	cout << mf.flow(source, sink) << '\n';
	for(auto [u, v, id] : edges) {
		auto [from, index] = mf.pos[id];
		if(mf.g[from][index].cap) continue;
		int r = u/m, c = u%m, nr = v/m, nc = v%m;
		if(nr == r+1) a[r][c] = 'v', a[nr][nc] = '^';
		if(nr == r-1) a[r][c] = '^', a[nr][nc] = 'v';
		if(nc == c+1) a[r][c] = '>', a[nr][nc] = '<';
		if(nc == c-1) a[r][c] = '<', a[nr][nc] = '>';
	}
	for(auto& s : a) cout << s << '\n';
}
