#include "../utilities/template.h"

#include "../../content/data-structures/Treap.h"

int op(int a, int b) { return a + b; }
int e() { return 0; }
using Tree = Treap<int, op, e>;
using Node = Tree::Node;

pair<Node*, Node*> split2(Node* n, int v) {
	if (!n) return {};
	if (n->val >= v) {
		auto pa = split2(n->l, v);
		n->l = pa.second;
		n->recalc();
		return {pa.first, n};
	} else {
		auto pa = split2(n->r, v);
		n->r = pa.first;
		n->recalc();
		return {n, pa.second};
	}
}

string cat(const string& a, const string& b) { return a + b; }
string identity() { return {}; }
using StringTree = Treap<string, cat, identity>;

int ra() {
	static unsigned x;
	x *= 4176481;
	x += 193861934;
	return x >> 1;
}

int main() {
	srand(3);
	rep(it,0,1000) {
		vector<Node> nodes;
		vi exp;
		rep(i,0,10) {
			nodes.emplace_back(i*2+2);
			exp.emplace_back(i*2+2);
		}
		Node* n = 0;
		rep(i,0,10)
			n = Tree::merge(n, &nodes[i]);

		int v = rand() % 25;
		int left = Tree::cnt(split2(n, v).first);
		int rleft = (int)(lower_bound(all(exp), v) - exp.begin());
		assert(left == rleft);
	}

	rep(it,0,10000) {
		vector<Node> nodes;
		vi exp;
		rep(i,0,10) nodes.emplace_back(i);
		rep(i,0,10) exp.emplace_back(i);
		Node* n = 0;
		rep(i,0,10)
			n = Tree::merge(n, &nodes[i]);

		int i = ra() % 11, j = ra() % 11;
		if (i > j) swap(i, j);
		int k = ra() % 11;
		if (i < k && k < j) continue;

		Tree::move(n, i, j, k);
		// cerr << i << ' ' << j << ' ' << k << endl;

		int nk = (k >= j ? k - (j - i) : k);
		vi iv(exp.begin() + i, exp.begin() + j);
		exp.erase(exp.begin() + i, exp.begin() + j);
		exp.insert(exp.begin() + nk, all(iv));

		int ind = 0;
		Tree::each(n, [&](int x) {
			// cerr << x << ' ';
			assert(x == exp[ind++]);
		});
		// cerr << endl;
	}

	rep(n,0,20) {
		vector<StringTree::Node> nodes;
		string expected;
		rep(i,0,n) {
			expected += char('a' + i);
			nodes.emplace_back(string(1, char('a' + i)));
		}
		StringTree::Node* root = 0;
		for (auto& node : nodes) root = StringTree::merge(root, &node);
		rep(l,0,n+1) rep(r,l,n+1)
			assert(StringTree::prod(root, l, r) == expected.substr(l, r - l));
	}
	cout<<"Tests passed!"<<endl;
}
