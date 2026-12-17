/**
 * Author: Shariar Abdullah Nafi
 * Description: Policy-based ordered set, ordered map, and
 * ordered multiset (via pair trick) with order statistics.
 * Usage: ordered_set<int> s; s.order_of_key(x); *s.find_by_order(k);
 * Time: O(\log N)
 */
#pragma once

#include <ext/pb_ds/assoc_container.hpp> /** keep-include */
#include <ext/pb_ds/tree_policy.hpp> /** keep-include */
using namespace __gnu_pbds;

template<typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag,
	tree_order_statistics_node_update>;

template<typename K, typename V>
using ordered_map = tree<K, V, less<K>, rb_tree_tag,
	tree_order_statistics_node_update>;

template<typename T>
struct ordered_multiset {
	ordered_set<pair<T, int>> s;
	int uid = 0;

	void insert(T x) { s.insert({x, uid++}); }
	void erase(T x) {
		auto it = s.lower_bound({x, 0});
		if (it != s.end() && it->first == x) s.erase(it);
	}
	int order_of_key(T x) { return s.order_of_key({x, 0}); }
	int order_of_key_leq(T x) {
		return s.order_of_key({x, INT_MAX});
	}
	T find_by_order(int k) { return s.find_by_order(k)->first; }
	int size() { return s.size(); }
	bool contains(T x) {
		auto it = s.lower_bound({x, 0});
		return it != s.end() && it->first == x;
	}
};
