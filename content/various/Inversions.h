/**
 * Author: Shariar Abdullah Nafi
 * Description: Counts inversions (pairs $i < j$ with $a[i] >
 * a[j]$) using Coordinate Compression + Fenwick Tree. Equals
 * min adjacent swaps to sort a; works for negative/$10^{18}$.
 * Usage: long long inv = countInversions(a);
 * Time: O(N \log N)
 */
#pragma once

#include "CoordCompress.h"
#include "../data-structures/FenwickTree.h"

long long countInversions(vector<long long> a) {
	auto vals = compress(a, 1);
	FenwickTree bit(vals.size());
	long long inv = 0;
	for (int i = 0; i < (int)a.size(); i++) {
		inv += i - bit.query(a[i]);
		bit.update(a[i], 1);
	}
	return inv;
}
