/**
 * Author: Shariar Abdullah Nafi
 * Description: Bitwise Trie (B=30; use 60 and long long for 64-bit).
 * Use for max/min XOR, dynamic XOR with erase, or count (x XOR y) < k.
 * Usage: BinaryTrie bt; bt.insert(x); bt.maxXor(x); bt.erase(x);
 * Time: O(B) per operation
 */
#pragma once

struct BinaryTrie {
	static const int B = 30;
	struct Node { int nxt[2] = {-1, -1}, cnt = 0; };
	vector<Node> t{Node()};

	void insert(int x) {
		int u = 0;
		t[u].cnt++;
		for (int b = B - 1; b >= 0; b--) {
			int bit = (x >> b) & 1;
			if (t[u].nxt[bit] == -1) {
				t[u].nxt[bit] = t.size();
				t.emplace_back();
			}
			u = t[u].nxt[bit];
			t[u].cnt++;
		}
	}
	void erase(int x) { // assumes x is in trie
		int u = 0;
		t[u].cnt--;
		for (int b = B - 1; b >= 0; b--) {
			u = t[u].nxt[(x >> b) & 1];
			t[u].cnt--;
		}
	}
	int bestXor(int x, int want) const { // want=1 max, 0 min
		if (t[0].cnt == 0) return -1;
		int u = 0, res = 0;
		for (int b = B - 1; b >= 0; b--) {
			int bit = ((x >> b) & 1) ^ want;
			int go = t[u].nxt[bit];
			if (go != -1 && t[go].cnt > 0)
				res |= want << b, u = go;
			else {
				res |= (want ^ 1) << b;
				u = t[u].nxt[bit ^ 1];
			}
		}
		return res;
	}
	int maxXor(int x) const { return bestXor(x, 1); }
	int minXor(int x) const { return bestXor(x, 0); }
	int countLess(int x, int k) const { // count y: (x^y) < k
		int u = 0, res = 0;
		for (int b = B - 1; b >= 0 && u != -1; b--) {
			int xb = (x >> b) & 1, kb = (k >> b) & 1;
			if (kb) {
				int same = t[u].nxt[xb];
				if (same != -1) res += t[same].cnt;
				u = t[u].nxt[xb ^ 1];
			} else u = t[u].nxt[xb];
		}
		return res;
	}
};
