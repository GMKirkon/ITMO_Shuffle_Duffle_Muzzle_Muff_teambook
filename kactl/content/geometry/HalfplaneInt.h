/**
 * Author: andreyDaggr
 * Date: 2024
 * License: CC0
 * Source: google
 * Description: Intersects left half-planes. Appends the box
 *  $[-inf,inf]^2$ to H and sorts H in place.
 * Time: O(n \log n)
 * Status: Compared against the original implementation
 */
struct Halfplane {
	Point p, pq;
	long double angle;
	Halfplane() {}
	Halfplane(const Point& a, const Point& b) : p(a), pq(b-a) {
		angle = atan2l(pq.y, pq.x);
	}
	bool out(const Point& r) { return cross(pq, r-p) < -eps; }
	bool operator<(const Halfplane& h) const {
		return angle < h.angle;
	}
	friend Point inter(const Halfplane& s, const Halfplane& t) {
		long double a = cross(t.p-s.p, t.pq) / cross(s.pq, t.pq);
		return s.p + s.pq*a;
	}
};

vector<Point> hp_intersect(vector<Halfplane>& H) {
	Point b[] = {Point(inf,inf), Point(-inf,inf),
	             Point(-inf,-inf), Point(inf,-inf)};
	for (int i=0; i<4; ++i) H.emplace_back(b[i], b[(i+1)%4]);
	sort(H.begin(), H.end());
	deque<Halfplane> q;
	auto head = [&] { return inter(q[0], q[1]); };
	auto tail = [&] { return inter(q.back(), q[q.size()-2]); };
	for (auto& h : H) {
		while (q.size() > 1 && h.out(tail())) q.pop_back();
		while (q.size() > 1 && h.out(head())) q.pop_front();
		if (!q.empty() && fabsl(cross(h.pq, q.back().pq)) < eps) {
			if (dot(h.pq, q.back().pq) < 0.0) return {};
			if (!h.out(q.back().p)) continue;
			q.pop_back();
		}
		q.push_back(h);
	}
	while (q.size() > 2 && q.front().out(tail())) q.pop_back();
	while (q.size() > 2 && q.back().out(head())) q.pop_front();
	if (q.size() < 3) return {};
	vector<Point> res(q.size());
	for (size_t i=0; i<q.size(); ++i)
		res[i] = inter(q[i], q[(i+1)%q.size()]);
	return res;
}
