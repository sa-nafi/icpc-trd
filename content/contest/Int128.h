/**
 * Author: Shariar Abdullah Nafi
 * Description: Fast I/O for 128-bit ints (up to $\pm 1.7\cdot
 * 10^{38}$). Standard cin/cout do not support 128-bit ints.
 * Usage: __int128 x = read128(); print128(x);
 * Time: O(\log_{10} |x|)
 */
#pragma once

__int128 read128() {
	__int128 x = 0, f = 1;
	int ch = getchar();
	while (ch != EOF && (ch < '0' || ch > '9')) {
		if (ch == '-') f = -1;
		ch = getchar();
	}
	while (ch >= '0' && ch <= '9') {
		x = x * 10 + (ch - '0');
		ch = getchar();
	}
	return x * f;
}

void print128(__int128 x) {
	unsigned __int128 u = x;
	if (x < 0) putchar('-'), u = -u;
	if (u > 9) print128(u / 10);
	putchar((int)(u % 10) + '0');
}
