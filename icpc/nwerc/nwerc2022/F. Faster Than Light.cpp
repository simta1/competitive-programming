#include <bits/stdc++.h>
#include <unistd.h>
using namespace std;
using ll = long long;

template <typename T>
struct Point {
	T x, y;
	Point() = default;
	Point(T x, T y) : x(x), y(y) {}
	template <typename U> Point(const Point<U> &other) : x(static_cast<T>(other.x)), y(static_cast<T>(other.y)) {}
	bool operator<(const Point &other) const { return tie(x, y) < tie(other.x, other.y); }
	bool operator<=(const Point &other) const { return tie(x, y) <= tie(other.x, other.y); }
	bool operator==(const Point &other) const { return tie(x, y) == tie(other.x, other.y); }
	Point operator-(const Point &other) const { return {x-other.x, y-other.y}; }
	Point operator+(const Point &p) const { return {x+p.x, y+p.y}; }
	Point operator*(T k) const { return {x*k, y*k}; }
	Point operator/(T k) const { return {x/k, y/k}; }
	friend T dot(Point a, Point b) { return a.x*b.x+a.y*b.y; }
	friend T cross(Point a, Point b) { return a.x*b.y-a.y*b.x; }
	friend int ccw(Point a, Point b, Point c) {
		T v = cross(b-a,c-a);
		return (v>0)-(v<0);
	}
	friend bool onPS(Point p, Point a, Point b) {
		return ccw(a, b, p) == 0 && dot(p - a, p - b) <= 0;
	}
};

template <typename T>
vector<Point<T>> getConvexHull(vector<Point<T>> ps) { // O(NlogN)
	sort(ps.begin(), ps.end());
	ps.erase(unique(ps.begin(), ps.end()), ps.end());
	if (ps.empty()) return {};
	sort(ps.begin() + 1, ps.end(), [&](auto &a, auto &b) {
		int dir = ccw(ps[0], a, b);
		return dir ? dir > 0 : a < b;
	});
	vector<Point<T>> h;
	for (auto &p : ps) {
		while (h.size() >= 2 && ccw(h[h.size() - 2], h[h.size() - 1], p) <= 0) h.pop_back();
		h.push_back(p);
	}
	return h; // CCW order
}

template <typename T>
vector<Point<T>> minkowski(vector<Point<T>> h1, vector<Point<T>> h2) {
	if (h1.empty() || h2.empty()) return {};
	auto cmpYX = [](const auto &a, const auto &b) {
        return tie(a.y, a.x) < tie(b.y, b.x);
    };
    rotate(h1.begin(), min_element(h1.begin(), h1.end(), cmpYX), h1.end());
    rotate(h2.begin(), min_element(h2.begin(), h2.end(), cmpYX), h2.end());
	int n = h1.size(), m = h2.size();
	if (n == 1) {
        for (auto &p : h2) p = p + h1[0];
        return h2;
    }
    if (m == 1) {
        for (auto &p : h1) p = p + h2[0];
        return h1;
    }
	vector<Point<T>> d1, d2;
	for (int i = 0; i < n; i++) d1.push_back(h1[(i + 1) % n] - h1[i]);
	for (int i = 0; i < m; i++) d2.push_back(h2[(i + 1) % m] - h2[i]);
	auto half = [](Point<T> p) {
        return p.y < 0 || (p.y == 0 && p.x < 0);
    };
    auto cmp = [&](Point<T> a, Point<T> b) {
        if (half(a) != half(b)) return half(a) < half(b);
        return cross(a, b) > 0;
    };
	int i = 0, j = 0;
	vector<Point<T>> res = {h1[0] + h2[0]};
	while (i < n || j < m) {
		Point<T> d(0, 0);
		if (j == m || (i < n && cmp(d1[i], d2[j]))) d = d1[i++];
		else if (i == n || cmp(d2[j], d1[i])) d = d2[j++];
		else d = d1[i++] + d2[j++];
		res.push_back(res.back() + d);
	}
	res.pop_back();
	return res;
}

struct Frac {
	ll a, b;
	bool operator<(const Frac &o) const {
		return a * o.b < b * o.a;
	}
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	vector<array<int, 4>> v(n);
	for (auto &[x1, y1, x2, y2] : v) cin >> x1 >> y1 >> x2 >> y2;

	if ([&]() {
		int lbx = 0, ubx = 1e9;
		int lby = 0, uby = 1e9;
		vector<Point<ll>> p1, p2, p3, p4;
		for (auto &[x1, y1, x2, y2] : v) {
			lbx = max(lbx, x1);
			ubx = min(ubx, x2);
			lby = max(lby, y1);
			uby = min(uby, y2);
			p1.emplace_back(-x1, -y1);
			p2.emplace_back(x2, y2);
			p3.emplace_back(-x1, -y2);
			p4.emplace_back(x2, y1);
		}
		if (lbx <= ubx || lby <= uby) return true;
		auto h1 = minkowski(getConvexHull(p1), getConvexHull(p2));
		if ([&]() {
			Frac lb = {0, 1}, ub = {1, 0};
			for (auto [x, y] : h1) {
				if (y == 0) {
					if (x < 0) return false;
					else continue;
				}
				else if (y > 0) lb = max(lb, Frac{-x, y});
				else ub = min(ub, Frac{x, -y});
			}
			return !(ub < lb);
		}()) return true;

		auto h2 = minkowski(getConvexHull(p3), getConvexHull(p4));
		if ([&]() {
			Frac lb = {-1, 0}, ub = {0, 1};
			for (auto [x, y] : h2) {
				if (y == 0) {
					if (x < 0) return false;
					else continue;
				}
				else if (y > 0) lb = max(lb, Frac{-x, y});
				else ub = min(ub, Frac{x, -y});
			}
			return !(ub < lb);
		}()) return true;

		return false;
	}()) cout << "possible";
	else cout << "impossible";
	return 0;
}
