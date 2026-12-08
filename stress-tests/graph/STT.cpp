#include "../utilities/template.h"
#include "../../content/graph/STT.h"

struct Subtree {
	struct Vertex { ll a, b; };
	struct Path { ll mul, add; };
	struct Point { ll sum; };
	static constexpr ll mod = 998244353;
	static Path vertex(Vertex v) { return {v.a, v.b}; }
	static Point addEdge(Path p) { return {p.add}; }
	static Path addVertex(Point p, Vertex v) {
		return {v.a, (v.a*p.sum+v.b)%mod};
	}
	static Point rake(Point p, Point q) { return {(p.sum+q.sum)%mod}; }
	static Path compress(Path p, Path q) {
		return {p.mul*q.mul%mod, (p.mul*q.add+p.add)%mod};
	}
};

int main() {
	mt19937 rng(42);
	rep(n,1,90) rep(shape,0,3) {
		vc<vi> g(n);
		rep(v,1,n) {
			int p = shape == 0 ? int(rng()%v) : shape == 1 ? 0 : v-1;
			g[p].push_back(v), g[v].push_back(p);
		}
		int root = rng()%n;
		vc<Subtree::Vertex> a(n, {2, 1});
		StaticTopTree<Subtree> st(g,root);
		st.init([&](int v) { return a[v]; });
		auto brute = [&](auto& self, int v, int p) -> ll {
			ll sum = 0;
			for (int u : g[v]) if (u != p) sum += self(self,u,v);
			return (sum*a[v].a+a[v].b)%Subtree::mod;
		};
		rep(i,0,80) {
			assert(st.get().add == brute(brute,root,-1));
			int v = rng()%n;
			a[v] = {ll(rng()%10),ll(rng()%100)};
			st.set(v,a[v]);
		}
	}
}
