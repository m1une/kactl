/**
 * Author: Informatical KU B-flow
 * License: CC0
 * Description: Minkowski sum of strict CCW convex hulls.
 * Empty hulls, points and segments are allowed. Coordinates and
 * cross products must fit in ll.
 * Time: $O(N+M)$
 */
#pragma once
#include "Point.h"

vc<Point<ll>> minkowskiSum(vc<Point<ll>> a, vc<Point<ll>> b) {
	if (a.empty() || b.empty()) return {};
	using Pt = Point<ll>;
	auto start = [](vc<Pt>& p) {
		auto cmp = [](Pt x, Pt y) { return tie(x.y,x.x)<tie(y.y,y.x); };
		rotate(p.begin(),min_element(all(p),cmp),p.end());
	};
	start(a), start(b);
	int n = sz(a), m = sz(b), i = 0, j = 0;
	auto half = [](Pt p) { return p.y<0 || (!p.y && p.x<0); };
	vc<Pt> out;
	do {
		out.push_back(a[i%n]+b[j%m]);
		Pt u = a[(i+1)%n]-a[i%n], v = b[(j+1)%m]-b[j%m];
		ll turn = half(u)==half(v) ? u.cross(v) : half(v)-half(u);
		bool takeA = n>1 && i<n && (m==1 || j==m || turn>=0);
		bool takeB = m>1 && j<m && (n==1 || i==n || turn<=0);
		i += takeA, j += takeB;
	} while ((n>1 && i<n) || (m>1 && j<m));
	return out;
}
