/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Simon Lindholm)
 * Description: Add/remove [L, R) half-open intervals in a set
 * of disjoint intervals (merges overlapping ranges).
 * Usage: set<pair<int,int>> is; addInterval(is, l, r);
 * Time: O(\log N)
 */
#pragma once

using Itv = pair<int, int>;
set<Itv>::iterator addInterval(set<Itv>& is, int L, int R) {
	if (L == R) return is.end();
	auto it = is.lower_bound({L, R}), before = it;
	while (it != is.end() && it->first <= R) {
		R = max(R, it->second);
		before = it = is.erase(it);
	}
	if (it != is.begin() && (--it)->second >= L) {
		L = min(L, it->first);
		R = max(R, it->second);
		is.erase(it);
	}
	return is.insert(before, {L, R});
}

void removeInterval(set<Itv>& is, int L, int R) {
	if (L == R) return;
	auto it = addInterval(is, L, R);
	auto r2 = it->second;
	if (it->first == L) is.erase(it);
	else (int&)it->second = L;
	if (R != r2) is.emplace(R, r2);
}
