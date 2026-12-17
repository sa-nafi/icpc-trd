/**
 * Author: Shariar Abdullah Nafi
 * Description: Venice Technique: multiset supporting O(1)
 * global shift addAll(delta) to all elements, plus insert,
 * erase, getMin, and getMax. Use for melting snow piles,
 * shifting thresholds, or global +delta/-delta set queries.
 * Usage: VeniceSet vs; vs.insert(x); vs.addAll(d); vs.getMin();
 * Time: O(\log N) insert/erase, O(1) addAll/getMin/getMax
 */
#pragma once

struct VeniceSet {
	multiset<long long> s;
	long long off = 0;
	void insert(long long x) { s.insert(x - off); }
	void erase(long long x) {
		auto it = s.find(x - off);
		if (it != s.end()) s.erase(it);
	}
	void addAll(long long delta) { off += delta; }
	long long getMin() const { return *s.begin() + off; }
	long long getMax() const { return *s.rbegin() + off; }
	int size() const { return s.size(); }
};
