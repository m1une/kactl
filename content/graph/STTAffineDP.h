/**
 * Author: Informatical KU B-flow
 * License: CC0
 * Description: Static top tree example for
 * $dp_v=a_v\sum_{u\text{ child of }v} dp_u+b_v$.
 * A path stores $ax+b$, where x is the missing heavy child's DP.
 * A light subtree has no missing child, so evaluate it at 0.
 * At the root, get().b is the answer: $2(3+4)+1=15$ in the
 * example. Changing the last child from 4 to 5 makes it 17.
 */
#pragma once
#include "STT.h"
#include "../number-theory/Modint.h"

struct STTAffineDP {
	struct Vertex { mint a,b; };
	struct Path { mint a,b; };
	using Point = mint;
	static Path vertex(Vertex v) { return {v.a,v.b}; }
	static Point addEdge(Path p) { return p.b; }
	static Point rake(Point p,Point q) { return p+q; }
	static Path addVertex(Point p,Vertex v) {
		return {v.a,v.a*p+v.b};
	}
	static Path compress(Path p,Path q) {
		return {p.a*q.a,p.a*q.b+p.b};
	}
};
void sttExample() {
	StaticTopTree<STTAffineDP> st({{1,2},{0},{0}});
	STTAffineDP::Vertex v[] = {{2,1},{1,3},{1,4}};
	st.init([&](int i) { return v[i]; });
	assert(st.get().b == 15);
	st.set(2,{1,5});
	assert(st.get().b == 17);
}
