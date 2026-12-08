/**
 * Author: Per Austrin
 * Date: 2004-02-08
 * License: CC0
 * Description: Finds distinct real roots of a nonzero polynomial
 * in the closed interval [xmin, xmax], up to numerical tolerance.
 * Usage: polyRoots({{2,-3,1}},-1e9,1e9) // solve x^2-3x+2 = 0
 * Time: O(n^2 \log(1/\epsilon))
 */
#pragma once

#include "Polynomial.h"

vector<double> polyRoots(Poly p, double xmin, double xmax) {
	while (!p.a.empty() && p.a.back() == 0) p.a.pop_back();
	if (sz(p.a) < 2 || xmin > xmax) return {};
	if (sz(p.a) == 2) {
		double x = -p.a[0]/p.a[1];
		if (xmin <= x && x <= xmax) return {x};
		return {};
	}
	vector<double> ret;
	Poly der = p;
	der.diff();
	auto dr = polyRoots(der, xmin, xmax);
	dr.push_back(xmax);
	double l = xmin, a = p(l);
	Poly scale = p;
	for (double& c : scale.a) c = abs(c);
	if (abs(a) <= 1e-12*scale(abs(l))) ret.push_back(l), a = 0;
	for (double h : dr) if (l < h) {
		double b = p(h);
		if (abs(b) <= 1e-12*scale(abs(h))) ret.push_back(h), b = 0;
		else if (a && (a < 0) != (b < 0)) {
			double lo = l, hi = h;
			rep(it,0,60) {
				double m = (lo+hi)/2;
				if ((p(m) < 0) == (a < 0)) lo = m;
				else hi = m;
			}
			ret.push_back((lo+hi)/2);
		}
		l = h, a = b;
	}
	return ret;
}
