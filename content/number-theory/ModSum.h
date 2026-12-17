/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Floor sum and mod sum of arithmetic progression:
 * divsum(to, c, k, m) = $\sum_{i=0}^{to-1} \lfloor(ki+c)/m\rfloor$,
 * modsum(to, c, k, m) = $\sum_{i=0}^{to-1} ((ki+c) \bmod m)$.
 * Usage: unsigned long long s = divsum(n, c, k, m);
 * Time: O(\log m)
 */
#pragma once

unsigned long long sumsq(unsigned long long to) {
	return to / 2 * ((to - 1) | 1); // overflow-safe sum 0..to-1
}

unsigned long long divsum(unsigned long long to,
		unsigned long long c, unsigned long long k,
		unsigned long long m) {
	unsigned long long res = k / m * sumsq(to) + c / m * to;
	k %= m, c %= m;
	if (!k) return res;
	unsigned long long to2 = (to * k + c) / m;
	return res + (to - 1) * to2 - divsum(to2, m - 1 - c, m, k);
}

long long modsum(unsigned long long to, long long c,
		long long k, long long m) {
	c = (c % m + m) % m;
	k = (k % m + m) % m;
	return to * c + k * sumsq(to) - m * divsum(to, c, k, m);
}
