/**
 * Author: miie
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore
 * Description: A multiset of strings over an alphabet of consecutive characters.
 * `count(s)` returns the multiplicity of $s$, and `count\_prefix(s)` returns the
 * number of stored strings having $s$ as a prefix. Multiplicities must remain non-negative.
 * Usage: Trie<> trie; trie.add(s); trie.count(s); trie.count_prefix(prefix);
 * Time: $O(|s|)$ per operation.
 * Status: stress-tested
 */
#pragma once

template<int ALPHA = 26, char FIRST = 'a'>
struct Trie {
	struct Node {
		Node* nxt[ALPHA]{};
		ll cnt = 0, pref = 0;
	};
	Node* root = new Node;
	Trie() = default;
	Trie(const Trie&) = delete;
	Trie& operator=(const Trie&) = delete;
	~Trie() {
		vector<Node*> st{root};
		while (!st.empty()) {
			Node* cur = st.back();
			st.pop_back();
			for (Node* p : cur->nxt) if (p) st.push_back(p);
			delete cur;
		}
	}

	void add(const string& s, ll d = 1) {
		Node* cur = root;
		cur->pref += d;
		for (char c : s) {
			int b = c - FIRST;
			assert(0 <= b && b < ALPHA);
			if (!cur->nxt[b]) cur->nxt[b] = new Node;
			cur = cur->nxt[b];
			cur->pref += d;
		}
		cur->cnt += d;
	}

	Node* find(const string& s) const {
		Node* cur = root;
		for (char c : s) {
			int b = c - FIRST;
			assert(0 <= b && b < ALPHA);
			cur = cur->nxt[b];
			if (!cur) return nullptr;
		}
		return cur;
	}

	ll count(const string& s) const {
		Node* cur = find(s);
		return cur ? cur->cnt : 0;
	}

	ll count_prefix(const string& s) const {
		Node* cur = find(s);
		return cur ? cur->pref : 0;
	}
};
