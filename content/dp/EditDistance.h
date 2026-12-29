/**
 * Author: Shariar Abdullah Nafi
 * Description: Edit (Levenshtein) Distance from s1 to s2 with
 * insert, delete, replace costs (default 1, 1, 1).
 * Usage: ll d = editDistance(s1, s2);
 * Time: O(N \cdot M), O(M) space
 */
#pragma once

ll editDistance(const string& s1, const string& s2,
		ll ins = 1, ll del = 1,
		ll rep = 1) {
	int m = s1.size(), n = s2.size();
	vector<ll> cur(n + 1, 0);
	for (int j = 0; j <= n; j++) cur[j] = j * ins;
	for (int i = 1; i <= m; i++) {
		ll prev = cur[0];
		cur[0] = i * del;
		for (int j = 1; j <= n; j++) {
			ll tmp = cur[j];
			if (s1[i - 1] == s2[j - 1]) cur[j] = prev;
			else cur[j] = min({cur[j - 1] + ins,
				prev + rep, cur[j] + del});
			prev = tmp;
		}
	}
	return cur[n];
}
