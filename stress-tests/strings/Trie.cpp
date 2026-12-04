#include "../utilities/template.h"

#include "../../content/strings/Trie.h"

string randomString(mt19937& rng) {
	string s(rng() % 6, 'a');
	for (char& c : s) c = char('a' + int(rng() % 3));
	return s;
}

int main() {
	mt19937 rng(1);
	Trie<3> trie;
	map<string, ll> expected;

	for (int step = 0; step < 10000; step++) {
		string s = randomString(rng);
		if (!expected[s] || rng() % 2) {
			trie.add(s);
			expected[s]++;
		} else {
			trie.add(s, -1);
			expected[s]--;
		}

		for (int query = 0; query < 10; query++) {
			string t = randomString(rng);
			assert(trie.count(t) == expected[t]);
			ll prefixes = 0;
			for (auto& [value, multiplicity] : expected)
				if (value.compare(0, t.size(), t) == 0) prefixes += multiplicity;
			assert(trie.count_prefix(t) == prefixes);
		}
	}
	cout << "Tests passed!" << endl;
}
