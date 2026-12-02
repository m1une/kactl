/**
 * Author: someone on Codeforces
 * Date: 2017-03-14
 * Source: folklore
 * Description: A short self-balancing sequence tree with monoid products.
 * $op$ must be associative and $e()$ must return its identity element.
 * Usage: Treap<int, op, e> tr; Treap<int, op, e>::Node node(value);
 * Time: $O(\log N)$
 * Status: stress-tested
 */
#pragma once

template<class S, auto op, auto e>
struct Treap {
	struct Node {
		Node *l = 0, *r = 0;
		S val, acc;
		int y, c = 1;
		Node(S val) : val(val), acc(val), y(rand()) {}
		void recalc() {
			c = cnt(l) + cnt(r) + 1;
			acc = op(prod(l), op(val, prod(r)));
		}
	};

	static int cnt(Node* n) { return n ? n->c : 0; }
	static S prod(Node* n) { return n ? n->acc : e(); }

	template<class F> static void each(Node* n, F f) {
		if (n) { each(n->l, f); f(n->val); each(n->r, f); }
	}

	static pair<Node*, Node*> split(Node* n, int k) {
		if (!n) return {};
		if (cnt(n->l) >= k) { // "n->val >= k" for lower_bound(k)
			auto [L,R] = split(n->l, k);
			n->l = R;
			n->recalc();
			return {L, n};
		} else {
			auto [L,R] = split(n->r,k - cnt(n->l) - 1); // and just "k"
			n->r = L;
			n->recalc();
			return {n, R};
		}
	}

	static Node* merge(Node* l, Node* r) {
		if (!l) return r;
		if (!r) return l;
		if (l->y > r->y) {
			l->r = merge(l->r, r);
			return l->recalc(), l;
		} else {
			r->l = merge(l, r->l);
			return r->recalc(), r;
		}
	}

	static Node* ins(Node* t, Node* n, int pos) {
		auto [l,r] = split(t, pos);
		return merge(merge(l, n), r);
	}

	static S prod(Node*& t, int l, int r) {
		auto [a,bc] = split(t, l);
		auto [b,c] = split(bc, r - l);
		S ans = prod(b);
		t = merge(a, merge(b, c));
		return ans;
	}

	// Example application: move the range [l, r) to index k
	static void move(Node*& t, int l, int r, int k) {
		Node *a, *b, *c;
		tie(a,b) = split(t, l); tie(b,c) = split(b, r - l);
		if (k <= l) t = merge(ins(a, b, k), c);
		else t = merge(a, ins(c, b, k - r));
	}
};
