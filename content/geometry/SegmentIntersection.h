/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Victor Lecomte, chilli)
 * Description:\\
\begin{minipage}{75mm}
Segment intersection of a-b and c-d: returns 0 pts (none),
1 pt (unique), or 2 pts (overlap endpoints). Note: use
Point<double> unless intersection coords are guaranteed integer.
\end{minipage}
\begin{minipage}{15mm}
\includegraphics[width=\textwidth]{content/geometry/SegmentIntersection}
\end{minipage}
 * Usage: auto v = segInter(a, b, c, d); // v.size() == 0, 1, 2
 * Time: O(1)
 */
#pragma once

#include "Point.h"
#include "OnSegment.h"

template<class P> vector<P> segInter(P a, P b, P c, P d) {
	auto oa = c.cross(d, a), ob = c.cross(d, b),
	     oc = a.cross(b, c), od = a.cross(b, d);
	// single non-endpoint intersection check
	if (sgn(oa) * sgn(ob) < 0 && sgn(oc) * sgn(od) < 0)
		return {(a * ob - b * oa) / (ob - oa)};
	set<P> s;
	if (onSegment(c, d, a)) s.insert(a);
	if (onSegment(c, d, b)) s.insert(b);
	if (onSegment(a, b, c)) s.insert(c);
	if (onSegment(a, b, d)) s.insert(d);
	return vector<P>(s.begin(), s.end());
}
