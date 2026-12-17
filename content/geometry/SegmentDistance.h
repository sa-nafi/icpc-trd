/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Ulf Lundstrom)
 * Description:\\
\begin{minipage}{75mm}
Shortest Euclidean distance from point p to segment s-e.
\end{minipage}
\begin{minipage}{15mm}
\vspace{-10mm}
\includegraphics[width=\textwidth]{content/geometry/SegmentDistance}
\end{minipage}
 * Usage: bool onSeg = segDist(a, b, p) < 1e-9; // Point<double>
 * Time: O(1)
 */
#pragma once

#include "Point.h"

double segDist(Point<double> s, Point<double> e,
		Point<double> p) {
	if (s == e) return (p - s).dist();
	auto d = (e - s).dist2();
	auto t = min(d, max(.0, (p - s).dot(e - s)));
	return ((p - s) * d - (e - s) * t).dist() / d;
}
