/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Jakob Kogler, chilli, pajenegod)
 * Description: Fast segmented sieve generating all primes < LIM
 * (1e6) and filling bitset isPrimeFast. Lower memory than basic sieve.
 * Usage: auto pr = eratosthenes(); if (isPrimeFast[p]) ...
 * Time: LIM=1e9 $\approx$ 1.5s
 */
#pragma once

const int LIM = 1e6;
bitset<LIM> isPrimeFast;
vector<int> eratosthenes() {
	const int S = (int)round(sqrt(LIM)), R = LIM / 2;
	vector<int> pr = {2}, sieve(S + 1);
	pr.reserve(int(LIM / log(LIM) * 1.1));
	vector<pair<int, int>> cp;
	for (int i = 3; i <= S; i += 2) if (!sieve[i]) {
		cp.push_back({i, i * i / 2});
		for (int j = i * i; j <= S; j += 2 * i) sieve[j] = 1;
	}
	for (int L = 1; L <= R; L += S) {
		array<bool, S> block{};
		for (auto& [p, idx] : cp)
			for (int i = idx; i < S + L; idx = (i += p))
				block[i - L] = 1;
		for (int i = 0; i < min(S, R - L); i++)
			if (!block[i]) pr.push_back((L + i) * 2 + 1);
	}
	for (int i : pr) isPrimeFast[i] = 1;
	return pr;
}
