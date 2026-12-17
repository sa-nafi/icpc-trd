/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Ulf Lundstrom)
 * Description:\\
\begin{minipage}{75mm}
Circumradius and circumcenter of non-collinear triangle ABC.
\end{minipage}
\begin{minipage}{15mm}
\vspace{-2mm}
\includegraphics[width=\textwidth]{content/geometry/circumcircle}
\end{minipage}
 * Usage: double r = ccRadius(A, B, C); Point<double> o = ccCenter(A, B, C);
 * Time: O(1)
 */
#pragma once

#include "Point.h"

double ccRadius(Point<double> A, Point<double> B,
		Point<double> C) {
	return (B - A).dist() * (C - B).dist() * (A - C).dist() /
		abs((B - A).cross(C - A)) / 2;
}

Point<double> ccCenter(Point<double> A, Point<double> B,
		Point<double> C) {
	Point<double> b = C - A, c = B - A;
	return A + (b * c.dist2() - c * b.dist2()).perp() /
		b.cross(c) / 2;
}
