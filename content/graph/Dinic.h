/**
 * Author: chilli
 * Date: 2019-04-26
 * License: CC0
 * Source: https://cp-algorithms.com/graph/dinic.html
 * Description: Max flow with nonnegative capacities. After flow,
 * leftOfMinCut gives residual reachability from the source.
 * This is a min cut when the sink is unreachable.
 * Time: $O(V^2 E)$, or $O(\sqrt{V}E)$ for bipartite matching.
 * Status: Tested on SPOJ FASTFLOW and SPOJ MATCHING, stress-tested
 */
#pragma once

struct Dinic {
    struct Edge { int to, rev; ll cap; };
    vc<vc<Edge>> g;
    vc<pair<int,int>> pos;
    vi lvl, iter;

    Dinic(int n): g(n), lvl(n), iter(n) {}

	int addEdge(int u, int v, ll cap) {
        int i = sz(g[u]), j = sz(g[v])+(u==v);
        pos.emplace_back(u, i);
        g[u].push_back({v, j, cap});
        g[v].push_back({u, i, 0});
        return sz(pos)-1;
    }
    void bfs(int s) {
        fill(all(lvl), 0);
        queue<int> q;
        q.push(s); lvl[s] = 1;
        while(!q.empty()) {
            int u = q.front(); q.pop();
            for(auto &e : g[u]) if(e.cap && !lvl[e.to]) {
                lvl[e.to] = lvl[u]+1;
                q.push(e.to);
            }
        }
    }
    ll dfs(int u, int t, ll f) {
        if(u == t || !f) return f;
        for(int &i = iter[u]; i < sz(g[u]); i++) {
            auto &e = g[u][i];
            if(lvl[e.to] != lvl[u]+1) continue;
            if(ll d = dfs(e.to, t, min(f, e.cap))) {
                e.cap -= d;
                g[e.to][e.rev].cap += d;
                return d;
            }
        }
        return 0;
    }
    ll flow(int s, int t, ll lim = LLONG_MAX) {
        assert(s != t && lim >= 0);
        ll f = 0, d;
        while(f < lim) {
            bfs(s);
            if(!lvl[t]) break;
            fill(all(iter), 0);
            while(f < lim && (d = dfs(s,t,lim-f))) f += d;
        }
        if(f == lim) bfs(s);
        return f;
    }
    bool leftOfMinCut(int v) { return lvl[v] != 0; }
};
