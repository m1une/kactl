/**
 * Author: Simon Lindholm, miie
 * Date: 2016-10-08
 * License: CC0
 * Source: me, AtCoder Library
 * Description: Dynamic lazy segment tree. $op$ and $e$ form a monoid on S,
 * $mapping(f, x)$ applies f to x, and $composition(f, g)$ returns $f \circ g$.
 * The actions F form a monoid with identity $id()$ and distribute over $op$.
 * Bounds are inclusive to the left and exclusive to the right.
 * maxRight(l, f) and minLeft(r, f) find the boundary where f(prod(...)) becomes false.
 * maxRight/minLeft require a monotone predicate with f(e()) = true.
 * Time: O(\log N) per operation
 * Usage: LazySegTree<S, op, e, F, mapping, composition, id> tree(0, n);
 * Status: stress-tested
 */
#pragma once

template <typename S, auto op, auto e, typename F, auto mapping,
		  auto composition, auto id>
struct LazySegTree {
	LazySegTree *l = 0, *r = 0;
	int lo, hi;
	S val = e();
	F lazy = id();
	LazySegTree(int lo, int hi) : lo(lo), hi(hi) {}
	LazySegTree(const vector<S>& v, int lo, int hi) : lo(lo), hi(hi) {
		if (lo + 1 < hi) {
			int mid = lo + (hi - lo) / 2;
			l = new LazySegTree(v, lo, mid);
			r = new LazySegTree(v, mid, hi);
			pull();
		} else if (lo < hi) val = v[lo];
	}
	~LazySegTree() { delete l; delete r; }
	LazySegTree(const LazySegTree&) = delete;
	LazySegTree& operator=(const LazySegTree&) = delete;
	S prod(int L, int R) {
		if (R <= lo || hi <= L) return e();
		if (L <= lo && hi <= R) return val;
		push();
		return op(l->prod(L, R), r->prod(L, R));
	}
	void apply(int L, int R, F f) {
		if (R <= lo || hi <= L) return;
		if (L <= lo && hi <= R) allApply(f);
		else {
			push();
			l->apply(L, R, f), r->apply(L, R, f);
			pull();
		}
	}
	template <class Pred> int maxRight(int L, Pred f) {
		S x = e();
		return maxRight(L, f, x);
	}
	template <class Pred> int minLeft(int R, Pred f) {
		S x = e();
		return minLeft(R, f, x);
	}
private:
	template <class Pred> int maxRight(int L, Pred& f, S& x) {
		if (hi <= L) return hi;
		if (L <= lo && f(op(x, val))) {
			x = op(x, val);
			return hi;
		}
		if (lo + 1 == hi) return lo;
		push();
		int res = l->maxRight(L, f, x);
		return res < l->hi ? res : r->maxRight(L, f, x);
	}
	template <class Pred> int minLeft(int R, Pred& f, S& x) {
		if (R <= lo) return lo;
		if (hi <= R && f(op(val, x))) {
			x = op(val, x);
			return lo;
		}
		if (lo + 1 == hi) return hi;
		push();
		int res = r->minLeft(R, f, x);
		return res > r->lo ? res : l->minLeft(R, f, x);
	}
	void pull() { val = op(l->val, r->val); }
	void allApply(F f) {
		val = mapping(f, val);
		lazy = composition(f, lazy);
	}
	void push() {
		if (!l) {
			int mid = lo + (hi - lo) / 2;
			l = new LazySegTree(lo, mid);
			r = new LazySegTree(mid, hi);
		}
		l->allApply(lazy), r->allApply(lazy);
		lazy = id();
	}
};
