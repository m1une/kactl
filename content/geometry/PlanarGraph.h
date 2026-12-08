/**
 * Author: KU
 * Description: Connected straight-line plane graph. Edges meet only at common
 * endpoints. Coordinate differences fit in \texttt{ll}. Edge $i=(u,v)$ has
 * directions $2i$ ($u$ to $v$) and $2i+1$. Each face is on the left of its
 * boundary walk. Includes the outer face. Dual edge $i$ corresponds to edge $i$.
 * Usage: PlanarGraph pg(p, edges); auto dual = pg.dualEdges();
 * Time: O(N+M\log(M+1))
 */
#pragma once

#include "Point.h"

struct PlanarGraph {
	using P = Point<ll>;
	vi face; // directed edge -> left face
	vector<vi> boundary; // face -> directed edges in order

	PlanarGraph(const vector<P>& p, const vector<pii>& edges) {
		vector<vi> out(sz(p));
		vector<P> dir;
		for (auto [u, v] : edges) {
			out[u].push_back(sz(dir));
			out[v].push_back(sz(dir)+1);
			dir.push_back(p[v]-p[u]);
			dir.push_back(p[u]-p[v]);
		}
		vi next(sz(dir));
		auto half = [](P a) { return a.y < 0 || (a.y == 0 && a.x < 0); };
		for (auto& outEdges : out) {
			sort(all(outEdges), [&](int e, int f) {
				P a = dir[e], b = dir[f];
				if (half(a) != half(b)) return half(a) < half(b);
				return (__int128)a.x*b.y > (__int128)a.y*b.x;
			});
			int k = sz(outEdges);
			rep(i,0,k) next[outEdges[i]^1] = outEdges[(i+k-1)%k];
		}
		face.assign(sz(dir), -1);
		for (int e = 0; e < sz(face); ++e) if (face[e] < 0) {
			int id = sz(boundary), f = e;
			boundary.emplace_back();
			do {
				face[f] = id;
				boundary.back().push_back(f);
				f = next[f];
			} while (f != e);
		}
		if (boundary.empty()) boundary.emplace_back();
	}
	vector<pii> dualEdges() const {
		vector<pii> dual;
		for (int e = 0; e < sz(face); e += 2)
			dual.emplace_back(face[e], face[e^1]);
		return dual;
	}
};
