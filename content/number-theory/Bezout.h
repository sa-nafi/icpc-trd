/**
 * Author: Shariar Abdullah Nafi
 * Description: Bezout's Identity: smallest positive value of
 * $ax + by$ is $g = \gcd(|a|,|b|)$, and $ax + by = c$ has
 * solutions iff $g \mid c$. Returns {g, {x, y}}, min x >= 0.
 * Usage: auto [g, xy] = bezout(a, b);
 * Time: O(\log(\min(|a|, |b|)))
 */
#pragma once

#include "euclid.h"

pair<long long, pair<long long, long long>> bezout(
		long long a, long long b) {
	if (a == 0 && b == 0) return {0, {0, 0}};
	long long x, y, g = euclid(llabs(a), llabs(b), x, y);
	if (a < 0) x = -x;
	if (b < 0) y = -y;
	if (b != 0) {
		long long step = llabs(b) / g;
		long long nx = (x % step + step) % step;
		y -= ((nx - x) / (b / g)) * (a / g);
		x = nx;
	}
	return {g, {x, y}};
}
