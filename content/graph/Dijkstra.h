/**
 * Author: KU
 * Description: Nonnegative edges $(v,w)$. Returns distances and predecessors
 *  (\texttt{-1} at the source and unreachable vertices).
 *  Finite distances must be below \texttt{LLONG\_MAX}, used for unreachable.
 * Usage: auto [dist, prev] = dijkstra(g, s);
 * Time: O(N+M\log(M+1))
 */
#pragma once

pair<vector<ll>, vi> dijkstra(const vector<vector<pair<int,ll>>>& g, int s) {
	vector<ll> d(sz(g), LLONG_MAX);
	vi prev(sz(g), -1);
	using State = pair<ll,int>;
	priority_queue<State, vector<State>, greater<>> q;
	q.emplace(d[s] = 0, s);
	while (!q.empty()) {
		auto [dv, v] = q.top(); q.pop();
		if (dv != d[v]) continue;
		for (auto [u, w] : g[v]) if (w < d[u] - dv) {
			prev[u] = v;
			q.emplace(d[u] = dv + w, u);
		}
	}
	return {move(d), move(prev)};
}
