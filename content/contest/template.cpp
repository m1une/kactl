#include <bits/stdc++.h>
#include <cassert>
using namespace std;

#pragma GCC optimize("O3")
#pragma GCC optimize("unroll-loops")

#define rep(i, a, b) for(long long i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
#define UNIQUE(x) (x).erase(unique(all(x)), (x).end())
using ll = long long;
using pii = pair<int, int>;
template <typename T> 
using vc = vector<T>;
using vi = vc<int>;
using vll = vc<ll>;

template <typename T1, typename T2>
inline bool chmin(T1 &a, T2 b) {
	if(a > b) { a = b; return true; }
	return false;
}

template <typename T1, typename T2>
inline bool chmax(T1 &a, T2 b) {
	if(a < b) { a = b; return true; }
	return false;
}

int main() {
	cin.tie(0)->sync_with_stdio(0);
	cin.exceptions(cin.failbit);
}
