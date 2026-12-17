/**
 * Author: Shariar Abdullah Nafi
 * Description: Polynomial rolling hash (0-indexed [l, r]). Use
 * for $O(1)$ substring equality, LCP binary search, or
 * palindromes. RandHash ($2^{61}-1$) is fastest/anti-hack;
 * DualHash avoids 128-bit ints.
 * Usage: RandHash h(s); h.get(l, r);
 * Time: O(n) build, O(1) query
 */
#pragma once

struct RandHash {
	using u64 = unsigned long long;
	static const u64 MOD = (1ULL << 61) - 1;
	static u64 base() {
		static const u64 B = mt19937_64(chrono::steady_clock::
			now().time_since_epoch().count())() % (MOD-1000) + 500;
		return B;
	}
	static u64 mul(u64 a, u64 b) {
		__uint128_t c = (__uint128_t)a * b;
		u64 r = (u64)(c & MOD) + (u64)(c >> 61);
		return r >= MOD ? r - MOD : r;
	}
	vector<u64> h, p;
	RandHash(const string& s) {
		int n = s.size();
		u64 B = base();
		h.assign(n + 1, 0), p.assign(n + 1, 1);
		for (int i = 1; i <= n; i++) {
			p[i] = mul(p[i - 1], B);
			h[i] = mul(h[i - 1], B) + (unsigned char)s[i - 1];
			if (h[i] >= MOD) h[i] -= MOD;
		}
	}
	u64 get(int l, int r) const { // 0-indexed [l, r]
		u64 res = h[r + 1] + MOD - mul(h[l], p[r - l + 1]);
		return res >= MOD ? res - MOD : res;
	}
};

struct DualHash {
	static const long long M1 = 1e9 + 7, M2 = 998244353;
	static const long long B1 = 131, B2 = 137;
	vector<long long> h1, p1, h2, p2;
	DualHash(const string& s) {
		int n = s.size();
		h1.assign(n + 1, 0), p1.assign(n + 1, 1);
		h2.assign(n + 1, 0), p2.assign(n + 1, 1);
		for (int i = 1; i <= n; i++) {
			int v = (unsigned char)s[i - 1];
			p1[i] = p1[i - 1] * B1 % M1;
			p2[i] = p2[i - 1] * B2 % M2;
			h1[i] = (h1[i - 1] * B1 + v) % M1;
			h2[i] = (h2[i - 1] * B2 + v) % M2;
		}
	}
	long long get(int l, int r) const { // 0-indexed [l, r]
		long long a = (h1[r+1] - h1[l]*p1[r-l+1]%M1 + M1) % M1;
		long long b = (h2[r+1] - h2[l]*p2[r-l+1]%M2 + M2) % M2;
		return a * M2 + b;
	}
};
