#include <bits/stdc++.h>
#include <cassert>
using namespace std;

#define rep(i, from, to) for (int i = from; i < (to); ++i)
#define all(x) x.begin(), x.end()
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int, int> pii;
template <typename T> using vc = vector<T>;
typedef vector<int> vi;
using vll = vc<ll>;

template <typename T1, typename T2>
inline bool chmin(T1& a, T2 b) {
	if (a > b) { a = b; return true; }
	return false;
}

template <typename T1, typename T2>
inline bool chmax(T1& a, T2 b) {
	if (a < b) { a = b; return true; }
	return false;
}
