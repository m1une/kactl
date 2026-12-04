/**
 * Author: Lucian Bicsi, miie
 * Date: 2017-10-31
 * License: CC0
 * Source: folklore
 * Description: Zero-indexed segment tree. Bounds are inclusive to the left and exclusive to the right.
 * $op$ must be associative and $e()$ must return its identity element.
 * maxRight(l, f) and minLeft(r, f) find the boundary where f(prod(...)) becomes false.
 * maxRight/minLeft require a monotone predicate with f(e()) = true.
 * Time: O(\log N)
 * Usage: SegTree<int, op, e> tree(n);
 * Status: stress-tested
 */
#pragma once

template <typename T, auto op, auto e>
struct SegTree {
	int n, lg = 0;
	vc<T> data;
	SegTree(int _n): n(_n) {
		while((1<<lg) < n) lg++;
		data.assign(2<<lg, e());
	}
	void set(int i, T x) {
		data[i+=(1<<lg)] = x;
		while(i>>=1) { data[i] = op(data[i*2], data[i*2+1]); }
	}
	T prod(int l, int r) {
		T lv = e(), rv = e();
		for(l += 1<<lg, r += 1<<lg; l < r; l >>= 1, r >>= 1) {
			if(l&1) lv = op(lv, data[l++]);
			if(r&1) rv = op(data[--r], rv);
		}
		return op(lv, rv);
	}
	template <class F> int maxRight(int l, F f) {
		if(l == n) return n;
		T val = e(); l += 1<<lg;
		do {
			while(!(l&1)) l >>= 1;
			if(!f(op(val, data[l]))) {
				while(l < 1<<lg) if(f(op(val, data[l*=2]))) {
					val = op(val, data[l++]);
				}
				return l-(1<<lg);
			}
			val = op(val, data[l++]);
		} while((l&-l) != l);
		return n;
	}
	template <class F> int minLeft(int r, F f) {
		if(!r) return 0;
		T val = e(); r += 1<<lg;
		do {
			--r;
			while(r > 1 && (r&1)) r >>= 1;
			if(!f(op(data[r], val))) {
				while(r < 1<<lg) if(f(op(data[r=r*2+1], val))) {
					val = op(data[r--], val);
				}
				return r-(1<<lg)+1;
			}
			val = op(data[r], val);
		} while((r&-r) != r);
		return 0;
	}
};
