/**
 * Author: Shariar Abdullah Nafi
 * Description: Chinese Remainder Theorem. Use to solve a
 * system x == a[i] (mod m[i]) even if m[i] are not coprime.
 * Returns {rem, lcm} with 0 <= rem < lcm, or {-1, -1} if none.
 * Usage: auto [rem, lcm] = crt(a, m);
 * Time: O(k \log(\text{lcm}))
 */
#pragma once

#include "euclid.h"

pair<ll, ll> crt(
		const vector<ll>& a, const vector<ll>& m) {
	ll r = 0, mod = 1;
	for (int i = 0; i < (int)a.size(); i++) {
		ll x, y, g = euclid(mod, m[i], x, y);
		ll diff = (a[i] - r) % m[i];
		if (diff < 0) diff += m[i];
		if (diff % g != 0) return {-1, -1};
		ll m2 = m[i] / g, lcm = mod * m2;
		ll step = (__int128)(diff / g) *
			((x % m2 + m2) % m2) % m2;
		r = (r + (__int128)mod * step) % lcm;
		mod = lcm;
	}
	return {r, mod};
}
