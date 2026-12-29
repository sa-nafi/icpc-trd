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
	multiset<ll> s;
	ll off = 0;
	void insert(ll x) { s.insert(x - off); }
	void erase(ll x) {
		auto it = s.find(x - off);
		if (it != s.end()) s.erase(it);
	}
	void addAll(ll delta) { off += delta; }
	ll getMin() const { return *s.begin() + off; }
	ll getMax() const { return *s.rbegin() + off; }
	int size() const { return s.size(); }
};
