/**
 * Author: Shariar Abdullah Nafi
 * Description: 2-SAT for n boolean variables (0-indexed 0..n-1).
 * addOr(x, vx, y, vy) forces (x==vx or y==vy). Use setVal(x, v)
 * for unit clause, addOr(x, !vx, y, vy) for implies.
 * Usage: TwoSAT ts(n); ts.addOr(0, 1, 1, 0); auto [ok, ans] = ts.solve();
 * Time: O(V + E)
 */
#pragma once

#include "SCC.h"

struct TwoSAT {
	int n;
	vector<vector<int>> g;
	TwoSAT(int n) : n(n), g(2 * n + 1) {}
	int id(int x, bool v) { return 2 * x + v + 1; }
	void addOr(int x, bool vx, int y, bool vy) {
		g[id(x, !vx)].push_back(id(y, vy));
		g[id(y, !vy)].push_back(id(x, vx));
	}
	void setVal(int x, bool v) { addOr(x, v, x, v); }
	pair<bool, vector<int>> solve() {
		auto [cnt, comp] = kosaraju(2 * n, g);
		vector<int> ans(n);
		for (int i = 0; i < n; i++) {
			if (comp[id(i, 0)] == comp[id(i, 1)]) return {false, {}};
			ans[i] = comp[id(i, 1)] > comp[id(i, 0)];
		}
		return {true, ans};
	}
};