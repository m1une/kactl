/**
 * Author: miie
 * Date: 2026-11-05
 * Description: Tree DP with vertex updates. Vertex is the input at
 * one vertex. Path maps a continuation below a heavy path to a
 * result at its top. Point summarizes finished light subtrees.
 * vertex starts a path; addEdge closes a child path for its parent.
 * rake merges light subtrees; addVertex attaches them to a vertex.
 * compress joins paths, upper first. See STTAffineDP.h.
 * Usage: StaticTopTree<DP> st(g, root); st.init(f);
 * st.set(v, x); auto rootPath = st.get();
 * Time: $O(N\log N)$ build, $O(\log N)$ update, $O(1)$ get.
 */
#pragma once

template<class DP> struct StaticTopTree {
	using Vertex = typename DP::Vertex;
	using Path = typename DP::Path;
	using Point = typename DP::Point;

	StaticTopTree(vc<vi> g, int root = 0)
		: g(move(g)), sub(this->g.size()), node(sub.size()),
		  val(sub.size()) {
		dfs(root,-1);
		top = chain(root);
		path.resize(sz(node)), point.resize(sz(node));
	}
	template<class F> void init(F f) {
		rep(i,0,sz(val)) val[i] = f(i);
		rep(i,0,sz(node)) pull(i);
	}
	void set(int v, const Vertex& x) {
		val[v] = x;
		for (; v != -1; v = node[v].par) pull(v);
	}
	const Path& get() const { return path[top]; }

private:
	enum Kind { VERTEX, EDGE, ATTACH, RAKE, COMPRESS };
	struct Node { int l, r, par, w; Kind kind; };
	vc<vi> g;
	vi sub;
	vc<Node> node;
	vc<Vertex> val;
	vc<Path> path;
	vc<Point> point;
	int top;

	void dfs(int v, int p) {
		node[v] = {-1,-1,-1,1,VERTEX};
		auto& ch = g[v];
		ch.erase(remove(all(ch), p), ch.end());
		sub[v] = 1;
		for (int& u : ch) {
			dfs(u,v);
			sub[v] += sub[u];
			if (sub[u] > sub[ch[0]]) swap(u,ch[0]);
		}
	}
	int link(Kind k, int a, int b = -1) {
		int i = sz(node), w = node[a].w;
		node[a].par = i;
		if (b != -1) node[b].par = i, w += node[b].w;
		node.push_back({a,b,-1,w,k});
		return i;
	}
	int merge(const vi& a, const vi& s, int l, int r, Kind k) {
		if (l+1 == r) return a[l];
		int h = s[l] + (s[r]-s[l])/2;
		int m = int(lower_bound(s.begin()+l+1,s.begin()+r,h)
		            -s.begin());
		m = min(m,r-1);
		return link(k,merge(a,s,l,m,k),merge(a,s,m,r,k));
	}
	int merge(const vi& a, Kind k) {
		vi s(1,0);
		for (int i : a) s.push_back(s.back()+node[i].w);
		return merge(a,s,0,sz(a),k);
	}
	int chain(int v) {
		vi a;
		while (true) {
			vi b;
			rep(i,1,sz(g[v])) b.push_back(link(EDGE,chain(g[v][i])));
			a.push_back(b.empty() ? v : link(ATTACH,merge(b,RAKE),v));
			if (g[v].empty()) return merge(a,COMPRESS);
			v = g[v][0];
		}
	}
	void pull(int i) {
		auto [a,b,p,w,k] = node[i];
		switch (k) {
		case VERTEX: path[i] = DP::vertex(val[i]); break;
		case EDGE: point[i] = DP::addEdge(path[a]); break;
		case ATTACH: path[i] = DP::addVertex(point[a],val[b]); break;
		case RAKE: point[i] = DP::rake(point[a],point[b]); break;
		case COMPRESS: path[i] = DP::compress(path[a],path[b]); break;
		}
	}
};
