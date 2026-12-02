#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)(x).size()
using ll = long long;

#include "../content/strings/Trie.h"

int main() {
	cin.tie(0)->sync_with_stdio(0);

	int N;
	cin >> N;
	Trie<> trie;
	using Node = Trie<>::Node;
	unordered_map<Node*, int> id;
	vector<Node*> nodes{trie.root};
	vector<int> parent{0}, terminal(N);
	id[trie.root] = 0;
	for (int i = 0; i < N; i++) {
		string s;
		cin >> s;
		trie.add(s);
		Node* cur = trie.root;
		int p = 0;
		for (char c : s) {
			cur = cur->nxt[c - 'a'];
			auto [it, inserted] = id.emplace(cur, sz(nodes));
			if (inserted) {
				nodes.push_back(cur);
				parent.push_back(p);
			}
			p = it->second;
		}
		terminal[i] = p;
	}

	int n = sz(nodes);
	vector<array<int, 26>> go(n);
	for (int v = 0; v < n; v++)
		for (int c = 0; c < 26; c++)
			if (nodes[v]->nxt[c]) go[v][c] = id[nodes[v]->nxt[c]];

	vector<int> suffix(n);
	queue<int> q;
	for (int c = 0; c < 26; c++) if (go[0][c]) q.push(go[0][c]);
	while (!q.empty()) {
		int v = q.front();
		q.pop();
		for (int c = 0; c < 26; c++) {
			int u = go[v][c];
			if (u) {
				suffix[u] = go[suffix[v]][c];
				q.push(u);
			} else {
				go[v][c] = go[suffix[v]][c];
			}
		}
	}

	cout << n << '\n';
	for (int v = 1; v < n; v++) cout << parent[v] << ' ' << suffix[v] << '\n';
	for (int v : terminal) cout << v << ' ';
	cout << '\n';
}
