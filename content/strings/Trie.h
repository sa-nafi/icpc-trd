/**
 * Author: Shariar Abdullah Nafi
 * Description: Lowercase 'a'-'z' Trie for prefix/word counts.
 * Use for dictionary lookup, prefix queries, and deletions.
 * Usage: Trie tr; tr.insert(s); tr.countPrefix(p); tr.erase(s);
 * Time: O(|S|) per operation
 */
#pragma once

struct Trie {
	struct Node {
		int nxt[26], pass = 0, end = 0;
		Node() { fill(nxt, nxt + 26, -1); }
	};
	vector<Node> t{Node()};

	void insert(const string& s) {
		int u = 0;
		t[u].pass++;
		for (char ch : s) {
			int c = ch - 'a';
			if (t[u].nxt[c] == -1) {
				t[u].nxt[c] = t.size();
				t.emplace_back();
			}
			u = t[u].nxt[c];
			t[u].pass++;
		}
		t[u].end++;
	}
	int countWord(const string& s) const {
		int u = 0;
		for (char ch : s) {
			u = t[u].nxt[ch - 'a'];
			if (u == -1) return 0;
		}
		return t[u].end;
	}
	int countPrefix(const string& s) const {
		int u = 0;
		for (char ch : s) {
			u = t[u].nxt[ch - 'a'];
			if (u == -1) return 0;
		}
		return t[u].pass;
	}
	bool erase(const string& s) {
		if (!countWord(s)) return false;
		int u = 0;
		t[u].pass--;
		for (char ch : s) {
			u = t[u].nxt[ch - 'a'];
			t[u].pass--;
		}
		t[u].end--;
		return true;
	}
};
