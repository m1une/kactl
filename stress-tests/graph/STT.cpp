#include "../utilities/template.h"
#include "../../content/graph/STTAffineDP.h"

int main() {
	sttExample();
	mt19937 rng(42);
	rep(n,1,90) rep(shape,0,3) {
		vc<vi> g(n);
		rep(v,1,n) {
			int p = shape == 0 ? int(rng()%v) : shape == 1 ? 0 : v-1;
			g[p].push_back(v), g[v].push_back(p);
		}
		int root = rng()%n;
		vc<STTAffineDP::Vertex> a(n, {2, 1});
		StaticTopTree<STTAffineDP> st(g,root);
		st.init([&](int v) { return a[v]; });
		auto brute = [&](auto& self, int v, int p) -> mint {
			mint sum = 0;
			for (int u : g[v]) if (u != p) sum += self(self,u,v);
			return sum*a[v].a+a[v].b;
		};
		rep(i,0,80) {
			assert(st.get().b == brute(brute,root,-1));
			int v = rng()%n;
			a[v] = {ll(rng()%10),ll(rng()%100)};
			st.set(v,a[v]);
		}
	}
}
