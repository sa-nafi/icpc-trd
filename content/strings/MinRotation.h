/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Stjepan Glavina)
 * Description: Duval/minimal rotation: returns starting index of
 * lexicographically smallest cyclic rotation of s.
 * Usage: rotate(v.begin(), v.begin() + minRotation(v), v.end());
 * Time: O(N)
 */
#pragma once

int minRotation(string s) {
	int a = 0, N = s.size();
	s += s;
	for (int b = 0; b < N; b++) {
		for (int k = 0; k < N; k++) {
			if (a + k == b || s[a + k] < s[b + k]) {
				b += max(0, k - 1);
				break;
			}
			if (s[a + k] > s[b + k]) { a = b; break; }
		}
	}
	return a;
}
