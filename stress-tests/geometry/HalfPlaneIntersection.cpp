#include "../utilities/template.h"
#include "../../content/geometry/HalfPlaneIntersection.h"
#include "../../content/geometry/HalfPlaneIntersectionFull.h"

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
	auto full = [](vc<L> h) { return halfPlaneIntersectionFull(h,10); };
	assert(area(full({})) == 400);
	vc<L> diagonal{{HP(-1,-1),HP(1,1)},{HP(2,2),HP(0,0)}};
	auto seg = full(diagonal);
	sort(all(seg));
	assert((seg == vc<HP>{HP(-10,-10),HP(10,10)}));
	assert(halfPlaneIntersection(diagonal,10).empty());
	assert((full({{HP(0,0),HP(1,0)},{HP(0,0),HP(0,-1)},
	              {HP(1,-1),HP(-1,1)}}) == vc<HP>{HP(0,0)}));
	assert(full({{HP(0,0),HP(0,1)},{HP(1,1),HP(1,0)}}).empty());
	assert((full({{HP(9,11),HP(10,10)}}) == vc<HP>{HP(10,10)}));
	assert(halfPlaneIntersection({L{HP(0,0),HP(0,1)},
	                               L{HP(1,1),HP(1,0)}},10).empty());
	vc<L> shallow{{HP(),HP(-1,1e-13L)},{HP(),HP(-1,-1e-13L)}};
	assert(abs(area(halfPlaneIntersection(shallow,10))-200) < 1e-8L);
	assert(abs(area(halfPlaneIntersection({{HP(),HP(-1,-0.L)}},10))-200) < 1e-8L);

	// Every constraint is active, making quadratic clipping expensive.
	vc<L> tangents;
	const int n = 32768;
	rep(i,0,n) {
		long double t = 2*acosl(-1)*i/n;
		HP p(cosl(t),sinl(t));
		tangents.emplace_back(p,p+p.perp());
	}
	reverse(all(tangents));
	auto circle = halfPlaneIntersection(tangents,2);
	assert(sz(circle) == n && abs(area(circle)-acosl(-1)) < 1e-7L);

	mt19937 rng(77);
	rep(it,0,1000) {
		HP a(int(rng()%5)-2,int(rng()%5)-2);
		HP d(int(rng()%7)-3,int(rng()%7)-3);
		if (d == HP()) continue;
		int k = int(rng()%4)-1;
		HP b = a+d*k, v = d.perp();
		vc<L> h{{a,a+d},{a+d,a},{a,a-v},{b,b+v}};
		shuffle(all(h),rng);
		auto q = full(h);
		assert(sz(q) == (k < 0 ? 0 : k == 0 ? 1 : 2));
		if (k >= 0)
			assert(any_of(all(q),[&](HP v) { return (v-a).dist() < 1e-9; }));
		if (k > 0)
			assert(any_of(all(q),[&](HP v) { return (v-b).dist() < 1e-9; }));
	}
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
		for (auto q : {halfPlaneIntersection(h,10),full(h)}) {
			assert(abs(area(p)-area(q)) < 1e-8L);
			for (HP v : q) for (auto [a,b] : h)
				assert(a.cross(b,v) >= -1e-8L);
		}
	}
}
