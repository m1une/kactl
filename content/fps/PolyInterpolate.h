/**
 * Author: Simon Lindholm
 * Date: 2017-05-10
 * License: CC0
 * Source: Wikipedia
 * Description: Given distinct points $(x_i,y_i)$ over a field, computes the
 * coefficients of the unique polynomial of degree less than $n$ passing through
 * them. For numerical precision with floating point, choose
 * $x_k=c\cos(k\pi/(n-1))$.
 * Usage: vector<T> coef = interpolate(x, y);
 * Time: $O(n^2)$
 * Status: stress-tested
 */
#pragma once

template<class T>
vector<T> interpolate(vector<T> x, vector<T> y) {
	int n = sz(x);
	assert(sz(y) == n);
	if (!n) return {};
	vector<T> res(n), temp(n);
	rep(k,0,n-1) rep(i,k+1,n)
		y[i] = (y[i] - y[k]) / (x[i] - x[k]);
	temp[0] = 1;
	rep(k,0,n) {
		T last = 0;
		rep(i,0,n) {
			res[i] += y[k] * temp[i];
			swap(last, temp[i]);
			temp[i] -= last * x[k];
		}
	}
	return res;
}
