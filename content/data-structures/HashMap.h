/**
 * Author: Shariar Abdullah Nafi
 * Source: Neal Wu / Codeforces splitmix64
 * Description: Anti-hack hash table using gp\_hash\_table and
 * splitmix64. Use find(k) != end() (no count() method).
 * Usage: hash_map<long long, int> mp;
 * Time: O(1) expected
 */
#pragma once

#include <ext/pb_ds/assoc_container.hpp> /** keep-include */
#include <chrono>
using namespace __gnu_pbds;

struct custom_hash {
	static uint64_t splitmix64(uint64_t x) {
		x += 0x9e3779b97f4a7c15;
		x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
		x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
		return x ^ (x >> 31);
	}
	size_t operator()(uint64_t x) const {
		static const uint64_t FIXED_RANDOM =
			chrono::steady_clock::now().time_since_epoch().count();
		return splitmix64(x + FIXED_RANDOM);
	}
};
template<typename K, typename V = int>
using hash_map = gp_hash_table<K, V, custom_hash>;
