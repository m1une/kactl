/**
 * Author: Informatical KU B-flow
 * License: CC0
 * Description: Intersects closed left half-planes with $[-b,b]^2$,
 * for positive b. Each line has two distinct points. Returns no
 * vertices, one point, two segment endpoints, or a CCW polygon.
 * eps is a distance tolerance; choose it for the coordinate scale.
 * Time: $O(N^2)$
 */
#pragma once
#include "Point.h"

using HP = Point<long double>;
vc<HP> halfPlaneIntersectionFull(const vc<pair<HP,HP>>& lines,
                          long double b, long double eps = 1e-12L) {
	vc<HP> p{HP(-b,-b),HP(b,-b),HP(b,b),HP(-b,b)};
	for (auto [a,c] : lines) {
		HP d = c-a;
		d = d/hypotl(d.x,d.y);
		auto side = [&](HP x) {
			long double s = d.cross(x-a);
			return abs(s) <= eps ? 0.L : s;
		};
		vc<HP> q;
		rep(i,0,sz(p)) {
			HP x = p[i], y = p[(i+1)%sz(p)];
			long double u = side(x), v = side(y);
			if (u >= 0) q.push_back(x);
			if (sgn(u)*sgn(v) < 0) q.push_back(x+(y-x)*(u/(u-v)));
		}
		p.swap(q);
		if (p.empty()) return {};
	}
	HP o = p[0], d;
	for (HP x : p) if ((x-o).dist2() > d.dist2()) d = x-o;
	long double len = hypotl(d.x,d.y);
	if (len <= eps) return {o};
	for (HP x : p) if (abs(d.cross(x-o)) > eps*len) return p;
	auto cmp = [&](HP x, HP y) { return d.dot(x-o) < d.dot(y-o); };
	auto [lo,hi] = minmax_element(all(p),cmp);
	return {*lo,*hi};
}
