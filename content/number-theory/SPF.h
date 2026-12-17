/**
 * Author: Shariar Abdullah Nafi
 * Description: Smallest Prime Factor (SPF) sieve. Use when
 * answering many prime factorization queries for $x \le 10^7$.
 * Usage: auto spf = buildSPF(n); auto f = factorSPF(x, spf);
 * Time: O(N \log \log N) build, O(\log x) per query
 */
#pragma once

vector<int> buildSPF(int n) {
	vector<int> spf(n + 1);
	iota(spf.begin(), spf.end(), 0);
	for (int i = 2; (long long)i * i <= n; i++)
		if (spf[i] == i)
			for (int j = i * i; j <= n; j += i)
				if (spf[j] == j) spf[j] = i;
	return spf;
}

vector<pair<int, int>> factorSPF(int x,
		const vector<int>& spf) {
	vector<pair<int, int>> res;
	while (x > 1) {
		int p = spf[x], cnt = 0;
		while (x % p == 0) x /= p, cnt++;
		res.push_back({p, cnt});
	}
	return res;
}
