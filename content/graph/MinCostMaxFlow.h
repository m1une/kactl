/**
 * Author: Stanford, miie
 * Date: 2026-12-04
 * License: CC0
 * Source: Stanford Notebook, folklore
 * Description: Min-cost max-flow using successive shortest paths.
 * If costs can be negative, call setpi before flow. Negative cost cycles are
 * not supported. flow(s, t, lim) returns the added flow and its cost.
 * Time: $O(F E \log V)$, where $F$ is the flow. $O(VE)$ for setpi.
 * Usage: MCF mcf(n); mcf.addEdge(u, v, cap, cost); auto [f, c] = mcf.flow(s, t);
 * Status: stress-tested
 */
#pragma once

struct MCF {
	static constexpr ll INFL = 1LL<<60;
	struct Edge {
		int to, rev;
		ll cap, cost;
	};
	int n;
	vc<vc<Edge>> g;
	vll pot, dist;
	vi pv, pe;

	MCF(int n): n(n), g(n), pot(n), dist(n), pv(n), pe(n) {}

	int addEdge(int u, int v, ll cap, ll cost) {
		if(u == v) return -1;
		int id = sz(g[u]);
		g[u].push_back({v, sz(g[v]), cap, cost});
		g[v].push_back({u, id, 0, -cost});
		return id;
	}

	pair<ll, ll> flow(int s, int t, ll lim = INFL) {
		assert(s != t);
		ll f = 0, c = 0;
		using P = pair<ll, int>;
		while(f < lim) {
			dist.assign(n, INFL);
			priority_queue<P, vc<P>, greater<P>> pq;
			pq.emplace(dist[s] = 0, s);
			while(!pq.empty()) {
				auto [d, u] = pq.top(); pq.pop();
				if(dist[u] != d) continue;
				rep(i, 0, sz(g[u])) {
					auto &e = g[u][i];
					ll nd = d + e.cost + pot[u] - pot[e.to];
					if(e.cap > 0 && chmin(dist[e.to], nd)) {
						pv[e.to] = u, pe[e.to] = i;
						pq.emplace(nd, e.to);
					}
				}
			}
			if(dist[t] == INFL) break;
			rep(i, 0, n) if(dist[i] != INFL)
				pot[i] += dist[i];

			ll df = lim - f;
			for(int v = t; v != s; v = pv[v])
				chmin(df, g[pv[v]][pe[v]].cap);
			for(int v = t; v != s; v = pv[v]) {
				auto &e = g[pv[v]][pe[v]];
				e.cap -= df;
				g[v][e.rev].cap += df;
			}
			f += df;
			c += df * (pot[t] - pot[s]);
		}
		return {f, c};
	}

	// Bellman-Ford: 負コスト辺がある場合に呼ぶ
	void setpi(int s) {
		pot.assign(n, INFL);
		pot[s] = 0;
		rep(k, 0, n) {
			bool upd = false;
			rep(u, 0, n) if(pot[u] != INFL) {
				for(auto &e : g[u]) if(e.cap > 0)
					upd |= chmin(pot[e.to], pot[u] + e.cost);
			}
			if(!upd) break;
			assert(k != n-1); // negative cycle
		}
		for(auto &x : pot) if(x == INFL) x = 0;
	}
};
