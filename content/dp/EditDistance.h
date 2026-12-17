/**
 * Author: Shariar Abdullah Nafi
 * Description: Edit (Levenshtein) Distance from s1 to s2 with
 * insert, delete, replace costs (default 1, 1, 1).
 * Usage: long long d = editDistance(s1, s2);
 * Time: O(N \cdot M), O(M) space
 */
#pragma once

long long editDistance(const string& s1, const string& s2,
		long long ins = 1, long long del = 1,
		long long rep = 1) {
	int m = s1.size(), n = s2.size();
	vector<long long> cur(n + 1, 0);
	for (int j = 0; j <= n; j++) cur[j] = j * ins;
	for (int i = 1; i <= m; i++) {
		long long prev = cur[0];
		cur[0] = i * del;
		for (int j = 1; j <= n; j++) {
			long long tmp = cur[j];
			if (s1[i - 1] == s2[j - 1]) cur[j] = prev;
			else cur[j] = min({cur[j - 1] + ins,
				prev + rep, cur[j] + del});
			prev = tmp;
		}
	}
	return cur[n];
}
