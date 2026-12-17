/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Ulf Lundstrom)
 * Description:\\
\begin{minipage}{72mm}
Cuts polygon by line s->e: discards LEFT side, keeps RIGHT side
(swap s, e to keep LEFT side!).
\end{minipage}
\begin{minipage}{14mm}
\includegraphics[width=\textwidth]{content/geometry/PolygonCut}
\end{minipage}
 * Usage: p = polygonCut(p, a, b); // Point<double>
 * Time: O(n)
 */
#pragma once

#include "Point.h"

vector<Point<double>> polygonCut(const vector<Point<double>>& poly,
		Point<double> s, Point<double> e) {
	vector<Point<double>> res;
	for (int i = 0, n = poly.size(); i < n; i++) {
		auto cur = poly[i], prev = i ? poly[i - 1] : poly.back();
		auto a = s.cross(e, cur), b = s.cross(e, prev);
		if ((a < 0) != (b < 0))
			res.push_back(cur + (prev - cur) * (a / (a - b)));
		if (a < 0) res.push_back(cur);
	}
	return res;
}
