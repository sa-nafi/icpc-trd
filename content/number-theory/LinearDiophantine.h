/**
 * Author: Shariar Abdullah Nafi
 * Description: Solve $ax + by = c$ in integers (exists iff
 * $\gcd(|a|,|b|) \mid c$) and count solutions in [minx,maxx] x
 * [miny,maxy]. Use for coin/step/grid line equations.
 * Usage: solveDiophantine(a, b, c, x, y, g);
 * Time: O(\log(\min(|a|, |b|)))
 */
#pragma once

#include "euclid.h"

bool solveDiophantine(ll a, ll b, ll c,
		ll& x, ll& y, ll& g) {
	if (a == 0 && b == 0)
		return g = 0, x = y = 0, c == 0;
	g = euclid(llabs(a), llabs(b), x, y);
	if (c % g != 0) return false;
	x *= c / g, y *= c / g;
	if (a < 0) x = -x;
	if (b < 0) y = -y;
	return true;
}

ll countDiophantine(ll a, ll b,
		ll c, ll minx, ll maxx,
		ll miny, ll maxy) {
	if (minx > maxx || miny > maxy) return 0;
	if (a == 0 && b == 0)
		return c == 0 ? (maxx - minx + 1) * (maxy - miny + 1) : 0;
	if (a == 0)
		return c % b == 0 && miny <= c / b && c / b <= maxy
			? maxx - minx + 1 : 0;
	if (b == 0)
		return c % a == 0 && minx <= c / a && c / a <= maxx
			? maxy - miny + 1 : 0;
	ll x, y, g;
	if (!solveDiophantine(a, b, c, x, y, g)) return 0;
	a /= g, b /= g;
	int sa = a > 0 ? 1 : -1, sb = b > 0 ? 1 : -1;
	auto sh = [&](ll k) { x += k * b; y -= k * a; };
	sh((minx - x) / b); if (x < minx) sh(sb);
	if (x > maxx) return 0;
	ll lx1 = x;
	sh((maxx - x) / b); if (x > maxx) sh(-sb);
	ll rx1 = x;
	sh(-(miny - y) / a); if (y < miny) sh(-sa);
	if (y > maxy) return 0;
	ll lx2 = x;
	sh(-(maxy - y) / a); if (y > maxy) sh(sa);
	ll rx2 = x;
	if (lx2 > rx2) swap(lx2, rx2);
	ll lx = max(lx1, lx2), rx = min(rx1, rx2);
	return lx > rx ? 0 : (rx - lx) / llabs(b) + 1;
}
