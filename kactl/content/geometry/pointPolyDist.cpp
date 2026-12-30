/**
 * Author: andreyDagger
 * Date: 2025-08-24
 * License: CC0
 * Description: Given convex polygon p ordered ccw and point z, finds distance from z to p. Assumes that z strictly outside. Requires some trivial geometry functions.
   Tangent: dir=+-1. If p is collinear with a[i],a[i+1], then no guarantee which point returns in tangent. Doesn't work if p=a[i]
 * Status: tested on https://acm.timus.ru/problem.aspx?space=1&num=2196
 */

template<class P> int tangent(const vector<P>& a, P p, int dir) {
    int n=a.size(), k=0;
    for (int d=bit_floor((unsigned)n); d; d>>=1)
        for (int i : {(k-d+n)%n, (k+d)%n})
            if ((a[i]-p).cross(a[k]-p)*dir>0) k=i;
    return k;
}

template<class P> double dist_from_point_to_polygon(vector<P>& p, P z) {
    int n=p.size(), l=tangent(p,z,-1), r=tangent(p,z,1);
    if (l>r) r+=n;
    while (l<r) {
        int m=(l+r)/2;
        if (dist2(p[m%n],z)<dist2(p[(m+1)%n],z)) r=m;
        else l=m+1;
    }
    auto edge=[&](int i){ return dist_from_point_to_seg(p[l%n],p[i%n],z); };
    return min(edge(l+1),edge(l+n-1));
}
