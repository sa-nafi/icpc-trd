/**
 * Author: Shariar Abdullah Nafi
 * Description: 1-indexed minimum spanning arborescence
 * (directed MST) rooted at r. Returns {-1, {}} if unreachable.
 * Usage: auto [cost, par] = dmst(n, r, edges);
 * Time: O(E \log V)
 */
#pragma once

#include "../data-structures/UnionFindRollback.h"

struct DirEdge { int a, b; long long w; };
struct Node { // lazy skew heap node
	DirEdge key;
	Node *l = 0, *r = 0;
	long long delta = 0;
	void prop() {
		key.w += delta;
		if (l) l->delta += delta;
		if (r) r->delta += delta;
		delta = 0;
	}
	DirEdge top() { prop(); return key; }
};
Node* merge(Node* a, Node* b) {
	if (!a || !b) return a ?: b;
	a->prop(), b->prop();
	if (a->key.w > b->key.w) swap(a, b);
	swap(a->l, (a->r = merge(b, a->r)));
	return a;
}
void pop(Node*& a) { a->prop(); a = merge(a->l, a->r); }

pair<long long, vector<int>> dmst(int n, int r,
		vector<DirEdge>& g) {
	RollbackUF uf(n + 1);
	vector<Node*> heap(n + 1);
	for (DirEdge e : g)
		heap[e.b] = merge(heap[e.b], new Node{e});
	long long res = 0;
	vector<int> seen(n + 1, -1), path(n + 1), par(n + 1, -1);
	seen[r] = r;
	vector<DirEdge> Q(n + 1), in(n + 1, {-1, -1, 0});
	deque<tuple<int, int, vector<DirEdge>>> cycs;
	for (int s = 1; s <= n; s++) {
		int u = s, qi = 0, w;
		while (seen[u] < 0) {
			if (!heap[u]) return {-1, {}};
			DirEdge e = heap[u]->top();
			heap[u]->delta -= e.w, pop(heap[u]);
			Q[qi] = e, path[qi++] = u, seen[u] = s;
			res += e.w, u = uf.find(e.a);
			if (seen[u] == s) { // found cycle, contract
				Node* cyc = 0;
				int end = qi, time = uf.time();
				do cyc = merge(cyc, heap[w = path[--qi]]);
				while (uf.join(u, w));
				u = uf.find(u), heap[u] = cyc, seen[u] = -1;
				cycs.push_front({u, time, {&Q[qi], &Q[end]}});
			}
		}
		for (int i = 0; i < qi; i++)
			in[uf.find(Q[i].b)] = Q[i];
	}
	for (auto& [u, t, comp] : cycs) { // restore sol (optional)
		uf.rollback(t);
		DirEdge inEdge = in[u];
		for (auto& e : comp) in[uf.find(e.b)] = e;
		in[uf.find(inEdge.b)] = inEdge;
	}
	for (int i = 1; i <= n; i++) par[i] = in[i].a;
	return {res, par};
}
