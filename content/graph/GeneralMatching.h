/**
 * Author: Simon Lindholm
 * Date: 2016-12-09
 * License: CC0
 * Source: http://www.mimuw.edu.pl/~mucha/pub/mucha_sankowski_focs04.pdf
 * Description: Matching for general graphs.
 * Fails with probability $N / mod$.
 * Time: O(N^3)
 * Status: not very well tested
 */
#pragma once

#include "../numerical/MatrixInverse-mod.h"

vector<pii> generalMatching(int N, vector<pii>& ed) {
	vc<vc<mint>> mat(N, vc<mint>(N)), A;
	for (auto [a,b] : ed) if (a != b) {
		mint r = rand();
		mat[a][b] = r, mat[b][a] = -r;
	}

	int r = matInv(A = mat), M = 2*N - r, fi, fj;
	assert(r % 2 == 0);

	if (M != N) do {
		mat.resize(M, vc<mint>(M));
		rep(i,0,N) {
			mat[i].resize(M);
			rep(j,N,M) {
				mint r = rand();
				mat[i][j] = r, mat[j][i] = -r;
			}
		}
	} while (matInv(A = mat) != M);

	vi has(M, 1); vector<pii> ret;
	rep(it,0,M/2) {
		rep(i,0,M) if (has[i])
			rep(j,i+1,M) if (A[i][j].x && mat[i][j].x) {
				fi = i; fj = j; goto done;
		} assert(0); done:
		if (fj < N) ret.emplace_back(fi, fj);
		has[fi] = has[fj] = 0;
		rep(sw,0,2) {
			mint a = A[fi][fj].inv();
			rep(i,0,M) if (has[i] && A[i][fj].x) {
				mint b = A[i][fj]*a;
				rep(j,0,M) A[i][j] -= A[fi][j]*b;
			}
			swap(fi,fj);
		}
	}
	return ret;
}
