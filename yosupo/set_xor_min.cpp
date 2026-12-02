#include <bits/stdc++.h>
using namespace std;

using ll = long long;

#include "../content/data-structures/BinaryTrie.h"

int main() {
	cin.tie(0)->sync_with_stdio(0);

	int Q;
	cin >> Q;
	BinaryTrie<int, 30> trie;
	unordered_set<int> values;
	values.reserve(Q);
	while (Q--) {
		int type, x;
		cin >> type >> x;
		if (type == 0) {
			if (values.insert(x).second) trie.add(x);
		} else if (type == 1) {
			if (values.erase(x)) trie.add(x, -1);
		} else {
			cout << trie.kth_element(0, x) << '\n';
		}
	}
}
