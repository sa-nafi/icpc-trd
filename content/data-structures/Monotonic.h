/**
 * Author: Shariar Abdullah Nafi
 * Description: 0-based Monotonic Stack (prev/next smaller index,
 * largest rectangle in histogram) and Deque Sliding Window Min
 * (flip >= to <= in loops for greater / max).
 * Usage: auto [L, R] = nearestSmaller(a); slidingMin(a, k);
 * Time: O(N)
 */
#pragma once

pair<vector<int>, vector<int>> nearestSmaller(
		const vector<long long>& a) {
	int n = a.size();
	vector<int> L(n, -1), R(n, n), st;
	for (int i = 0; i < n; i++) {
		while (!st.empty() && a[st.back()] >= a[i]) { // <= greater
			R[st.back()] = i;
			st.pop_back();
		}
		if (!st.empty()) L[i] = st.back();
		st.push_back(i);
	}
	return {L, R};
}

long long maxHistogram(const vector<long long>& h) {
	auto [L, R] = nearestSmaller(h);
	long long ans = 0;
	for (int i = 0; i < (int)h.size(); i++)
		ans = max(ans, h[i] * (R[i] - L[i] - 1));
	return ans;
}

vector<long long> slidingMin(const vector<long long>& a,
		int k) {
	vector<long long> res;
	deque<int> dq;
	for (int i = 0; i < (int)a.size(); i++) {
		while (!dq.empty() && a[dq.back()] >= a[i]) dq.pop_back();
		dq.push_back(i);
		if (dq.front() <= i - k) dq.pop_front();
		if (i >= k - 1) res.push_back(a[dq.front()]);
	}
	return res;
}