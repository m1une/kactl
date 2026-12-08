#include "../utilities/template.h"
#include "../../content/geometry/ConvexHull.h"
#include "../../content/geometry/MinkowskiSum.h"

int main() {
	mt19937 rng(33);
	auto polygon = [&](int n) {
		vc<P> p;
		rep(i,0,n) p.emplace_back(int(rng()%15)-7,int(rng()%15)-7);
		return convexHull(p);
	};
	rep(it,0,30000) {
		auto a = polygon(it%15), b = polygon((it/15)%15);
		vc<P> sums;
		for (P p : a) for (P q : b) sums.push_back(p+q);
		auto ref = convexHull(sums), got = minkowskiSum(a,b);
		if (!got.empty()) rotate(got.begin(),min_element(all(got)),got.end());
		assert(got == ref);
	}
}
