/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Lukas Polacek, Joshua Andersson)
 * Description: Modint wrapper (+, -, *, /, pow). Set Mod::mod
 * before use (division assumes gcd(a, mod) == 1).
 * Usage: Mod::mod = 998244353; Mod a = 5, b = 3; Mod c = a / b;
 * Time: O(1) ops, O(\log e) power/inverse
 */
#pragma once

#include <cassert>
#include "euclid.h"

struct Mod {
	static inline ll mod = 1000000007;
	ll x;
	Mod(ll y = 0) : Mod(y % mod + mod, 0) {}
	Mod(ll y, int) : x(y < mod ? y : y - mod) {}
	Mod operator+(Mod b) const { return {x + b.x, 0}; }
	Mod operator-(Mod b) const { return {x - b.x + mod, 0}; }
	Mod operator*(Mod b) const {
		return {(ll)((__int128)x * b.x % mod), 0};
	}
	Mod operator/(Mod b) const { return *this * invert(b); }
	Mod invert(Mod a) const {
		ll rx, ry, g = euclid(a.x, mod, rx, ry);
		assert(g == 1);
		return rx;
	}
	Mod operator^(ll e) const {
		Mod r(1), b = *this;
		for (; e > 0; e >>= 1, b = b * b)
			if (e & 1) r = r * b;
		return r;
	}
};
