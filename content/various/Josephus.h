/**
 * Author: Shariar Abdullah Nafi
 * Description: Josephus problem (0-indexed survivor; +1 for
 * 1-indexed) eliminating every k-th person from n. Use
 * josephus for $n \le 10^6$, josephusFast for $n \le 10^{18}$
 * with small k.
 * Usage: int s = josephus(n, k); josephusFast(n, k);
 * Time: O(n) for josephus, O(k \log n) for josephusFast
 */
#pragma once

int josephus(int n, int k) {
	int res = 0;
	for (int i = 2; i <= n; i++) res = (res + k) % i;
	return res;
}

long long josephusFast(long long n, long long k) {
	if (n <= 1) return 0;
	if (k == 1) return n - 1;
	if (k > n) {
		long long res = 0;
		for (long long i = 2; i <= n; i++) res = (res + k) % i;
		return res;
	}
	long long res = josephusFast(n - n / k, k) - n % k;
	if (res < 0) res += n;
	else res += res / (k - 1);
	return res;
}
