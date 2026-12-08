/**
 * Author: miie
 * Date: 2026-12-02
 * License: CC0
 * Description: 乱数生成例。固定シードは \texttt{engine.seed(42)}。
 */
#pragma once

random_device seed;
std::mt19937 engine(seed());

vc<pair<int, int>> rand_tree(int n) {
	vc<pair<int, int>> ret;
	rep(i, 1, n) ret.emplace_back(engine()%i+1, i+1);
	return ret;
}

vc<pair<int, int>> rand_graph(int n, int m) {
	auto es = rand_tree(n);
	vc<vc<bool>> g(n+1, vc<bool>(n+1, false));
	for(auto [u, v] : es) g[u][v] = g[v][u] = true;
	uniform_int_distribution<int> dist(1, n);
	while(sz(es) < m) {
		int u = dist(engine), v = dist(engine);
		if (u == v || g[u][v]) continue;
		es.emplace_back(u, v);
		g[u][v] = g[v][u] = true;
	}
	return es;
}

vi rand_vec(int n, int lo, int hi) {
	vi ret(n);
	uniform_int_distribution<int> dist(lo, hi);
	rep(i, 0, n) ret[i] = dist(engine);
	return ret;
}

vi shuffle_example(vi a) { shuffle(all(a), engine); return a; }
