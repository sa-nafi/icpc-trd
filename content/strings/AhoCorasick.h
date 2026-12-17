/**
 * Author: Shariar Abdullah Nafi
 * Description: Aho-Corasick automaton (lowercase 'a'-'z'). Use
 * to count occurrences of many patterns P[0..m-1] inside one
 * text T at once. Call add(pat) for all patterns, then build(),
 * then countAll(text).
 * Usage: AhoCorasick ac; ac.add(p); ac.build(); ac.countAll(t);
 * Time: O(\sum |P_i| + |T|)
 */
#pragma once

struct AhoCorasick {
	struct Node {
		int nxt[26]{}, fail = 0, freq = 0;
	};
	vector<Node> t{Node()};
	vector<int> endNode, bfs;

	int add(const string& s) {
		int u = 0;
		for (char ch : s) {
			int c = ch - 'a';
			if (!t[u].nxt[c]) {
				t[u].nxt[c] = t.size();
				t.emplace_back();
			}
			u = t[u].nxt[c];
		}
		endNode.push_back(u);
		return (int)endNode.size() - 1;
	}

	void build() {
		queue<int> q;
		for (int c = 0; c < 26; c++)
			if (t[0].nxt[c]) q.push(t[0].nxt[c]);
		while (!q.empty()) {
			int u = q.front();
			q.pop();
			bfs.push_back(u);
			for (int c = 0; c < 26; c++) {
				int v = t[u].nxt[c], f = t[t[u].fail].nxt[c];
				if (v) t[v].fail = f, q.push(v);
				else t[u].nxt[c] = f;
			}
		}
	}

	vector<int> countAll(const string& text) {
		for (auto& nd : t) nd.freq = 0;
		int u = 0;
		for (char ch : text) {
			u = t[u].nxt[ch - 'a'];
			t[u].freq++;
		}
		for (int i = (int)bfs.size() - 1; i >= 0; i--)
			t[t[bfs[i]].fail].freq += t[bfs[i]].freq;
		vector<int> res(endNode.size());
		for (int i = 0; i < (int)endNode.size(); i++)
			res[i] = t[endNode[i]].freq;
		return res;
	}
};
