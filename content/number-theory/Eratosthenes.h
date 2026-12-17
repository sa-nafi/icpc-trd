/**
 * Author: Shariar Abdullah Nafi
 * Description: Sieve of Eratosthenes. Use when you need all
 * primes <= n or O(1) primality checks up to $n \le 10^7$.
 * Usage: vector<char> ok; auto p = sieve(n, ok);
 * Time: O(N \log \log N)
 */
#pragma once

vector<int> sieve(int n, vector<char>& isPrime) {
	isPrime.assign(n + 1, 1);
	if (n >= 0) isPrime[0] = 0;
	if (n >= 1) isPrime[1] = 0;
	for (int i = 2; (long long)i * i <= n; i++)
		if (isPrime[i])
			for (int j = i * i; j <= n; j += i) isPrime[j] = 0;
	vector<int> primes;
	for (int i = 2; i <= n; i++)
		if (isPrime[i]) primes.push_back(i);
	return primes;
}
