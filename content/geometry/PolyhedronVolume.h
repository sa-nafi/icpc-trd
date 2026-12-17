/**
 * Author: Shariar Abdullah Nafi
 * Source: KACTL (Mattias de Zalenski)
 * Description: Volume of triangulated 3D polyhedron (faces CCW
 * outward; trilist entries have fields a, b, c vertex indices).
 * Usage: double vol = signedPolyVolume(pts3d, tris);
 * Time: O(|trilist|)
 */
#pragma once

template<class V, class L>
double signedPolyVolume(const V& p, const L& trilist) {
	double v = 0;
	for (auto i : trilist)
		v += p[i.a].cross(p[i.b]).dot(p[i.c]);
	return v / 6;
}
