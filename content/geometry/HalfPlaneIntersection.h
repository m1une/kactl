/**
 * Author: Informatical KU B-flow
 * License: CC0
 * Description: Intersects the closed left sides of directed lines with
 * the square $[-b,b]^2$, for positive b. Each line has two distinct points.
 * Returns CCW vertices or an empty vector for zero area.
 * Choose b and eps for the coordinate scale.
 * Time: $O(N\log N)$
 */
#pragma once
#include "Point.h"

using HP = Point<long double>;
vc<HP> halfPlaneIntersection(vc<pair<HP,HP>> lines,
                             long double b, long double eps = 1e-12L) {
	struct H { HP p,v; long double a; };
	HP c[] = {HP(-b,-b),HP(b,-b),HP(b,b),HP(-b,b)};
	rep(i,0,4) lines.emplace_back(c[i],c[(i+1)%4]);
	vc<H> hs;
	for (auto [p,q] : lines) {
		HP v = q-p;
		v = v/hypotl(v.x,v.y);
		hs.push_back({p,v,atan2l(v.y,v.x)});
	}
	sort(all(hs), [](H x,H y) { return x.a < y.a; });
	auto out = [&](H h, HP p) { return h.v.cross(p-h.p) < -eps; };
	auto meet = [](H x,H y) {
		return x.p+x.v*((y.p-x.p).cross(y.v)/x.v.cross(y.v));
	};
	deque<H> q;
	for (H h : hs) {
		while (sz(q)>1 && out(h,meet(q[sz(q)-2],q.back())))
			q.pop_back();
		while (sz(q)>1 && out(h,meet(q[0],q[1]))) q.pop_front();
		if (!q.empty() && abs(q.back().v.cross(h.v)) <= eps) {
			if (q.back().v.dot(h.v) < 0) return {};
			if (!out(h,q.back().p)) continue;
			q.pop_back();
		}
		q.push_back(h);
	}
	while (sz(q)>2 && out(q.front(),meet(q[sz(q)-2],q.back())))
		q.pop_back();
	while (sz(q)>2 && out(q.back(),meet(q[0],q[1]))) q.pop_front();
	if (sz(q)<3 || abs(q.front().v.cross(q.back().v)) <= eps)
		return {};
	vc<HP> p;
	rep(i,0,sz(q)) p.push_back(meet(q[i],q[(i+1)%sz(q)]));
	long double area = 0;
	rep(i,1,sz(p)-1) area += p[0].cross(p[i],p[i+1]);
	return area > eps*eps ? p : vc<HP>{};
}
