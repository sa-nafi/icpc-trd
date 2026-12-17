/**
 * Author: Shariar Abdullah Nafi
 * Description: Floyd's Hare and Tortoise cycle detection for
 * $x_{i+1} = f(x_i)$ from x0 in $O(1)$ space. Returns {mu,
 * lam}: mu = 0-indexed cycle start, lam = cycle length. Use on
 * functional graphs or huge sequences when visited array OOMs.
 * Usage: auto [mu, lam] = floydCycle(x0, f);
 * Time: O(\mu + \lambda), O(1) space
 */
#pragma once

template<class F>
pair<long long, long long> floydCycle(long long x0, F f) {
	long long t = f(x0), h = f(f(x0));
	while (t != h) t = f(t), h = f(f(h));
	long long mu = 0;
	h = x0;
	while (t != h) t = f(t), h = f(h), mu++;
	long long lam = 1;
	h = f(t);
	while (t != h) h = f(h), lam++;
	return {mu, lam};
}
