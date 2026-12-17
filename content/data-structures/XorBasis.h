/**
 * Author: Shariar Abdullah Nafi
 * Description: XOR Linear Basis (B=60 for 64-bit ints; 30 for int).
 * Use for max subset XOR, subset XOR membership, or distinct count
 * ($2^{rk}$). Combine two bases by inserting all basis[i] != 0.
 * Usage: XorBasis xb; xb.add(x); xb.maxXor(); xb.can(x);
 * Time: O(B) per op
 */
#pragma once

struct XorBasis {
	static const int B = 60;
	long long b[B]{};
	int rk = 0;

	bool add(long long x) {
		for (int i = B - 1; i >= 0; i--) if ((x >> i) & 1) {
			if (!b[i]) { b[i] = x; rk++; return true; }
			x ^= b[i];
		}
		return false;
	}
	bool can(long long x) const {
		for (int i = B - 1; i >= 0; i--)
			if ((x >> i) & 1) x ^= b[i];
		return x == 0;
	}
	long long maxXor(long long ans = 0) const {
		for (int i = B - 1; i >= 0; i--)
			ans = max(ans, ans ^ b[i]);
		return ans;
	}
};