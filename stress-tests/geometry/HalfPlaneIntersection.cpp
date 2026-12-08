#include "../utilities/template.h"
#include "../../content/geometry/HalfPlaneIntersection.h"

long double area(const vc<HP>& p) {
	long double sum = 0;
	rep(i,0,sz(p)) sum += p[i].cross(p[(i+1)%sz(p)]);
	return sum/2;
}
vc<HP> clip(const vc<HP>& poly, HP a, HP b) {
	vc<HP> out;
	rep(i,0,sz(poly)) {
		HP p = poly[i], q = poly[(i+1)%sz(poly)];
		long double x = a.cross(b,p), y = a.cross(b,q);
		if (x >= 0) out.push_back(p);
		if ((x < 0) != (y < 0)) out.push_back(p+(q-p)*(x/(x-y)));
	}
	return out;
}

int main() {
	assert(area(halfPlaneIntersection({},10)) == 400);
	using L = pair<HP,HP>;
	assert(halfPlaneIntersection({L{HP(0,0),HP(0,1)},
	                               L{HP(1,1),HP(1,0)}},10).empty());
	mt19937 rng(77);
	rep(it,0,30000) {
		vc<HP> p{HP(-10,-10),HP(10,-10),HP(10,10),HP(-10,10)};
		vc<L> h;
		auto point = [&]() {
			return HP(int(rng()%25)-12,int(rng()%25)-12);
		};
		rep(i,0,it%12) {
			HP a = point(), b = point();
			if (a == b) continue;
			h.emplace_back(a,b);
			p = clip(p,a,b);
		}
		auto q = halfPlaneIntersection(h,10);
		assert(abs(area(p)-area(q)) < 1e-8L);
		for (HP v : q) for (auto [a,b] : h)
			assert(a.cross(b,v) >= -1e-8L);
	}
}
