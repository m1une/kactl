#include "../utilities/template.h"

#include "../../content/data-structures/BinaryTrie.h"

int main() {
	mt19937 rng(1);
	BinaryTrie<int, 8> trie;
	vi values;

	assert(trie.kth_element(0) == -1);
	for (int step = 0; step < 3000; step++) {
		if (values.empty() || rng() % 2) {
			int x = rng() % 256;
			trie.add(x);
			values.push_back(x);
		} else {
			int at = int(rng() % values.size());
			trie.add(values[at], -1);
			values.erase(values.begin() + at);
		}

		int mask = rng() % 256;
		int x = rng() % 256;
		ll expected = 0;
		vi transformed;
		for (int v : values) {
			expected += ((v ^ mask) < x);
			transformed.push_back(v ^ mask);
		}
		assert(trie.count_less_than(x, mask) == expected);

		sort(all(transformed));
		for (int k = 0; k < sz(transformed); k++)
			assert(trie.kth_element(k, mask) == transformed[k]);
		assert(trie.kth_element(-1, mask) == -1);
		assert(trie.kth_element(sz(transformed), mask) == -1);
	}
	cout << "Tests passed!" << endl;
}
