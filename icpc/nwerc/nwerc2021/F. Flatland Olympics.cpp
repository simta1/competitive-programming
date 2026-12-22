#include <bits/stdc++.h>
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

struct BIT {
	vector<int> tree;
	BIT(int n) : tree(n + 1) {}
	void upd(int i) {
		for (; i < tree.size(); i += i & -i) ++tree[i];
	}
	int qry(int i) {
		int res = 0;
		for (; i > 0; i -= i & -i) res += tree[i];
		return res;
	}
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	Point<ll> a, b;
	cin >> a.x >> a.y >> b.x >> b.y;

	int n;
	cin >> n;

	vector<Point<ll>> ps[2];
	int cnt[2]{};
	for (int i = 0; i < n; i++) {
		Point<ll> p;
		cin >> p.x >> p.y;
		int dir = ccw(a, b, p);
		if (dir == 0) ++cnt[dot(b - a, p - a) > 0];
		else ps[dir > 0].push_back(p);
	}

	ll ans = cnt[0] * ll(cnt[0] - 1) / 2 + cnt[1] * ll(cnt[1] - 1) / 2;
	for (int dir = 0; dir < 2; dir++) if (!ps[dir].empty()) {
		sort(ps[dir].begin(), ps[dir].end(), [&](auto p1, auto p2) {
			int c = ccw(a, p1, p2);
			return c ? c > 0 : ccw(b, p1, p2) < 0;
		});

		vector<int> idxes(ps[dir].size());
		iota(idxes.begin(), idxes.end(), 0);
		sort(idxes.begin(), idxes.end(), [&](auto i1, auto i2) {
			auto p1 = ps[dir][i1];
			auto p2 = ps[dir][i2];
			return ccw(b, p1, p2) < 0;
		});
		vector<int> rank(ps[dir].size());
		rank[idxes[0]] = 1;
		for (int i = 1; i < rank.size(); i++) {
			auto p1 = ps[dir][idxes[i]];
			auto p2 = ps[dir][idxes[i - 1]];
			rank[idxes[i]] = rank[idxes[i - 1]] + abs(ccw(b, p1, p2));
		}

		BIT fw(*max_element(rank.begin(), rank.end()));
		for (auto i : rank) {
			ans += fw.qry(i);
			fw.upd(i);
		}
		swap(a, b);
	}
	cout << ans;

	return 0;
}
