/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Victor Lecomte, chilli)
 * Description:\\
\begin{minipage}{75mm}
Intersection of infinite lines s1-e1 and s2-e2. Returns
\{1, pt\} if unique, \{0, (0,0)\} if parallel, \{-1, (0,0)\} if same.
Use Point<double> unless intersection is integer; beware $X^3$ overflow.
\end{minipage}
\begin{minipage}{15mm}
\includegraphics[width=\textwidth]{content/geometry/lineIntersection}
\end{minipage}
 * Usage: auto [st, pt] = lineInter(s1, e1, s2, e2); // st==1
 * Time: O(1)
 */
#pragma once

#include "Point.h"

template<class P>
pair<int, P> lineInter(P s1, P e1, P s2, P e2) {
	auto d = (e1 - s1).cross(e2 - s2);
	if (d == 0) // parallel
		return {-(s1.cross(e1, s2) == 0), P(0, 0)};
	auto p = s2.cross(e1, e2), q = s2.cross(e2, s1);
	return {1, (s1 * p + e1 * q) / d};
}
