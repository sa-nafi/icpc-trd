/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Mattias de Zalenski, Fredrik Niemela)
 * Description: Computes multinomial $\frac{(\sum k_i)!}{k_1!k_2!\dots k_n!}$.
 * Usage: long long ways = multinomial(counts);
 * Time: O(\sum k_i)
 */
#pragma once

long long multinomial(const vector<int>& v) {
	long long c = 1, m = v.empty() ? 1 : v[0];
	for (int i = 1; i < (int)v.size(); i++)
		for (int j = 0; j < v[i]; j++) c = c * ++m / (j + 1);
	return c;
}
