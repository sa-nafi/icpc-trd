/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Barrett reduction: ~5x faster a \% b when b is a
 * runtime constant. Returns value in [0, 2b) congruent to a mod b
 * (subtract b once if result >= b).
 * Usage: FastMod fm(m); auto r = fm.reduce(a); if (r>=m) r-=m;
 * Time: O(1)
 */
#pragma once

struct FastMod {
	using u64 = unsigned long long;
	u64 b, m;
	FastMod(u64 b) : b(b), m(-1ULL / b) {}
	u64 reduce(u64 a) const { // a % b + (0 or b)
		return a - (u64)((__uint128_t(m) * a) >> 64) * b;
	}
};
