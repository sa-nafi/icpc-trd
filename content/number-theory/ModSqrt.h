/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Tonelli-Shanks modular square root: finds $x$ with
 * $x^2 \equiv a \pmod p$ for odd prime $p$ (other root is $p - x$).
 * Usage: ll x = modSqrt(a, p);
 * Time: O(\log^2 p) worst, O(\log p) typical
 */
#pragma once

#include <cassert>
#include "ModPow.h"

ll modSqrt(ll a, ll p) {
	a = (a % p + p) % p;
	if (a == 0) return 0;
	assert(modPow(a, (p - 1) / 2, p) == 1); // else no solution
	if (p % 4 == 3) return modPow(a, (p + 1) / 4, p);
	ll s = p - 1, n = 2;
	int r = 0, m;
	while (s % 2 == 0) ++r, s /= 2;
	// find a quadratic non-residue mod p
	while (modPow(n, (p - 1) / 2, p) != p - 1) ++n;
	ll x = modPow(a, (s + 1) / 2, p);
	ll b = modPow(a, s, p), g = modPow(n, s, p);
	for (;; r = m) {
		ll t = b;
		for (m = 0; m < r && t != 1; ++m) t = t * t % p;
		if (m == 0) return x;
		ll gs = modPow(g, 1LL << (r - m - 1), p);
		g = gs * gs % p, x = x * gs % p, b = b * g % p;
	}
}
