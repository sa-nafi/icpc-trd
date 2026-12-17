/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Ulf Lundstrom)
 * Description:\\
\begin{minipage}{75mm}
Signed distance from point p to infinite line ab (+ on left,
- on right from a->b; a==b gives NaN). Use fabs() for unsigned.
Watch out for overflow on long long coordinates.
\end{minipage}
\begin{minipage}{15mm}
\includegraphics[width=\textwidth]{content/geometry/lineDistance}
\end{minipage}
 * Usage: double d = fabs(lineDist(a, b, p));
 * Time: O(1)
 */
#pragma once

#include "Point.h"

template<class P>
double lineDist(P a, P b, P p) {
	return (double)(b - a).cross(p - a) / (b - a).dist();
}
