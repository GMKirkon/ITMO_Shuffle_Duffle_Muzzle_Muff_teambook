/**
 * Author: AndreyDagger
 * Description: Formal series mod $x^n$, low coefficients first.
 * C++20, Mint with binpow. NTT length at most $2^{23}$.
 * For inverse and division the denominator must have nonzero
 * constant term. ln returns $\log(a/a_0)$. exp needs $a_0=0$.
 * Usage: Polynomial::pow(a,k,n) // nonnegative k
 * Time: O(n \log n), plus O(\log k) for pow. Multipoint evaluation takes O(n \log^2 n).
 */
#pragma once
#include <cassert>

namespace Polynomial {
constexpr int md = 998244353;
using M = Mint<md>;
using P = vector<M>;

// DIF forward, DIT inverse. Frequencies in bit-reversed order.
void ntt(P& a, bool inv = false) {
	int n = sz(a);
	assert(has_single_bit((unsigned)n) && n <= (1<<23));
	static P w{0, 1};
	for (int k = sz(w); k < n; k *= 2) {
		M z = M::binpow(3, (md-1)/(2*k));
		w.resize(2*k);
		rep(i,k,2*k) w[i] = i&1 ? w[i/2]*z : w[i/2];
	}
	for (int h = 1; h < n; h *= 2) {
		int k = inv ? h : n/(2*h);
		for (int i = 0; i < n; i += 2*k) rep(j,0,k) {
			M &x = a[i+j], &y = a[i+j+k], t = x;
			if (inv) y *= w[k+j];
			x += y; y = t-y;
			if (!inv) y *= w[k+j];
		}
	}
	if (inv) {
		reverse(a.begin()+1, a.end());
		M z = M(1)/n;
		for (M& x : a) x *= z;
	}
}
P cut(const P& a, int n) {
	P b(n);
	copy_n(a.begin(), min(n,sz(a)), b.begin());
	return b;
}
P mul(const P& a, const P& b, int n = -1) {
	if (!n || a.empty() || b.empty()) return {};
	if (n < 0) n = sz(a)+sz(b)-1;
	int x = min(n,sz(a)), y = min(n,sz(b));
	int s = bit_ceil(unsigned(x+y-1));
	P c(s), d(s);
	copy_n(a.begin(),x,c.begin());
	copy_n(b.begin(),y,d.begin());
	ntt(c); ntt(d);
	rep(i,0,s) c[i] *= d[i];
	ntt(c,true);
	c.resize(n); return c;
}
P mul(P a, M k) { for (M& x : a) x *= k; return a; }
P add(P a, const P& b, bool neg = false) {
	a.resize(max(sz(a),sz(b)));
	rep(i,0,sz(b)) a[i] = neg ? a[i]-b[i] : a[i]+b[i];
	return a;
}
P sub(P a, const P& b) { return add(move(a),b,true); }

P derivative(const P& a, int n = INT_MAX) {
	P b(max(0,min(n,sz(a))-1));
	rep(i,0,sz(b)) b[i] = a[i+1]*(i+1);
	return b;
}
P integral(const P& a) {
	P b(sz(a)+1);
	rep(i,0,sz(a)) b[i+1] = a[i] / (i+1);
	return b;
}
P inverse(const P& a, int n) {
	assert(!a.empty() && a[0] != 0);
	if (!n) return {};
	P b{M(1)/a[0]};
	while (sz(b) < n) {
		int m = min(n,2*sz(b));
		b = mul(b,sub({2},mul(a,b,m)),m);
	}
	return b;
}
P divide(const P& a, const P& b, int n) {
	if (a.empty()) return P(n);
	return mul(a,inverse(b,n),n);
}
P ln(const P& a, int n) {
	if (!n) return {};
	return integral(divide(derivative(a,n),a,n-1));
}
P exp(const P& a, int n) {
	assert(a.empty() || a[0] == 0);
	if (!n) return {};
	P b{1};
	while (sz(b) < n) {
		int m = min(n,2*sz(b));
		P t = sub(cut(a,m),ln(b,m));
		t[0] += 1;
		b = mul(b,t,m);
	}
	return b;
}
P pow(const P& a, ll k, int n) {
	assert(k >= 0);
	if (!n) return {};
	if (!k) return cut({1},n);
	if (k == 1 || a.empty()) return cut(a,n);
	if (k == 2) return mul(a,a,n);
	int i = 0;
	while (i < min(n,sz(a)) && a[i] == 0) ++i;
	if (i == sz(a) || i > (n-1)/k) return P(n);
	int s = i*k, m = n-s;
	P b(a.begin()+i, a.begin()+min(sz(a),i+m));
	M c = M::binpow(a[i],k%(md-1));
	b = mul(exp(mul(ln(b,m),M(k%md)),m),c);
	b.insert(b.begin(),s,M(0));
	return b;
}

// Returns f(x[i]) in input order. Repeated points are OK.
P multipoint(P f, P x) {
	int n = sz(x);
	if (!n) return {};
	vector<P> t(2*n);
	rep(i,0,n) t[n+i] = {1,M(0)-x[i]};
	for (int i = n-1; i; --i) t[i] = mul(t[2*i],t[2*i+1]);
	f.resize(max(n,sz(f)));
	reverse(all(f));
	t[1] = divide(f,t[1],sz(f));
	// Multiply by the sibling and keep the child's suffix.
	rep(i,1,n) {
		int l = 2*i, r = l+1, m = sz(t[i]);
		P a = mul(t[i],t[r],m), b = mul(t[i],t[l],m);
		t[l].assign(a.end()-(sz(t[l])-1),a.end());
		t[r].assign(b.end()-(sz(t[r])-1),b.end());
	}
	rep(i,0,n) x[i] = t[n+i].back();
	return x;
}
}
