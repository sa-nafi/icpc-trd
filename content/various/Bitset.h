/**
 * Author: Shariar Abdullah Nafi
 * Description: std::bitset cheat sheet. Bitwise ops (\&, $|$,
 * \^{}, $<<$, $>>$) run in O(M/64) words (M must be compile-time
 * const). Use \_Find\_first/next to loop over set bits fast.
 * Usage: bitset<100> b; b.set(3); int c = b.count();
 * Time: O(M / 64) bitwise/count, O(1) test/set/flip
 */
#pragma once

void bitsetGuide() {
	bitset<8> a;             // 00000000 (all bits 0)
	bitset<8> b(20);         // 00010100 (from integer)
	bitset<8> c(string("1100")); // 00001100 (from binary str)
	b[1] = 1;                // set bit 1 to 1 (0-indexed)
	b.set(4, 0);             // set bit 4 to 0 (or 1)
	b.set(4);                // set bit 4 to 1 (default=1)
	b.set();                 // set ALL bits to 1
	b.reset(2);              // clear bit 2 to 0
	b.reset();               // clear ALL bits to 0
	b.flip(2);               // toggle bit 2 (0 <-> 1)
	b.flip();                // toggle ALL bits
	bool t = b.test(1);      // true if bit 1 == 1
	int ones = b.count();    // number of set bits (1s)
	int zeros = b.size() - ones; // b.size() = total bits (8)
	bool any1 = b.any();     // true if >= 1 bit is set
	bool all0 = b.none();    // true if NO bit is set
	bool all1 = b.all();     // true if ALL bits are set
	unsigned long long v = b.to_ullong(); // to integer
	string s = b.to_string();             // to "01..." string
	// Iterate set bits in O(M/64 + ones) (GCC extension):
	for (int i = b._Find_first(); i < (int)b.size();
			i = b._Find_next(i)) { /* use set bit i */ }
	(void)a; (void)c; (void)t; (void)zeros;
	(void)any1; (void)all0; (void)all1; (void)v; (void)s;
}
