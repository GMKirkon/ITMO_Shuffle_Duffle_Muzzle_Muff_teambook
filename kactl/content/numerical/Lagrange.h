/**
 * Author: Codex
 * Description: Given $y_i=P(i)$ for $0\le i\le n$, returns $P(x)$.
 * Requires $\deg P\le n < \mathrm{mod}$, prime modulus and reduced samples.
 * Time: O(n) with one modular inverse
 */
#pragma once

#include <cassert>
#include "../number-theory/ModularArithmetic.h"

Mod lagrange(const vector<Mod>& y, Mod x) {
	int n = sz(y)-1;
	assert(0 <= n && n < mod);
	x.x = (x.x % mod + mod) % mod;
	if (x.x <= n) return y[x.x];
	vector<Mod> p(n+1,1), f(n+1,1);
	rep(i,0,n) {
		p[i+1] = p[i] * (x-i);
		f[i+1] = f[i] * (i+1);
	}
	f[n] = Mod(1) / f[n];
	for (int i = n; i; --i) f[i-1] = f[i] * i;
	Mod ans = 0, s = 1;
	for (int i = n; i >= 0; --i) {
		ans = ans + p[i]*s*f[i]*f[n-i]*y[i];
		s = s * (Mod(i)-x);
	}
	return ans;
}
