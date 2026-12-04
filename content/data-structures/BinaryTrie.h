/**
 * Author: miie
 * Date: 2026-12-02
 * License: CC0
 * Source: folklore
 * Description: A multiset of non-negative $SIZE$-bit integers.
 * `add(x, d)` changes the multiplicity of $x$ by $d$; multiplicities must remain non-negative.
 * Usage: BinaryTrie<int, 30> trie; trie.add(x); trie.kth_element(k, mask);
 * Time: $O(SIZE)$ per operation.
 * Status: stress-tested
 */
#pragma once

template<class T, int SIZE>
struct BinaryTrie {
	struct Node {
		Node* nxt[2]{};
		ll cnt = 0;
		~Node() { delete nxt[0]; delete nxt[1]; }
	};
	Node* root = new Node;
	BinaryTrie() = default;
	BinaryTrie(const BinaryTrie&) = delete;
	BinaryTrie& operator=(const BinaryTrie&) = delete;
	~BinaryTrie() { delete root; }

	void add(T x, ll d = 1) {
		Node* cur = root;
		cur->cnt += d;
		for (int i = SIZE - 1; i >= 0; i--) {
			int b = x >> i & 1;
			if (!cur->nxt[b]) cur->nxt[b] = new Node;
			cur = cur->nxt[b];
			cur->cnt += d;
		}
	}

	ll count_less_than(T x, T mask = 0) const {
		Node* cur = root;
		ll ans = 0;
		for (int i = SIZE - 1; i >= 0 && cur; i--) {
			int b = mask >> i & 1;
			if (x >> i & 1) {
				if (cur->nxt[b]) ans += cur->nxt[b]->cnt;
				cur = cur->nxt[b ^ 1];
			} else {
				cur = cur->nxt[b];
			}
		}
		return ans;
	}

	T kth_element(ll k, T mask = 0) const {
		if (k < 0 || root->cnt <= k) return T(-1);
		Node* cur = root;
		T ans = 0;
		for (int i = SIZE - 1; i >= 0; i--) {
			int b = mask >> i & 1;
			ll left = cur->nxt[b] ? cur->nxt[b]->cnt : 0;
			if (k < left) {
				cur = cur->nxt[b];
			} else {
				k -= left;
				cur = cur->nxt[b ^ 1];
				ans |= T(1) << i;
			}
		}
		return ans;
	}
};
