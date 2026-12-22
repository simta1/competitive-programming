#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct P {
	ll x, y;
	bool operator==(const P &o) const {
		return tie(x, y) == tie(o.x, o.y);
	}
	bool operator<(const P &o) const {
		if (x != o.x) return x < o.x;
		return y < o.y;
	}
	P operator-(const P &o) const {
		return {x - o.x, y - o.y};
	}
	friend ll cross(P a, P b) {
		return a.x * b.y - a.y * b.x;
	}
	friend int ccw(P a, P b, P c) {
		ll cp = cross(b - a, c - a);
		return (cp > 0) - (cp < 0);
	}
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;
	if (n == 1) {
		cout << "4\n";
		return 0;
	}

	vector<P> ps;
	int mxs = -1e9,  mns = 1e9, mxd = -1e9, mnd = 1e9;
	for (int i = 0; i < n; i++) {
		int x, y;
		cin >> x >> y;
		mxs = max(mxs, x + y);
		mns = min(mns, x + y);
		mxd = max(mxd, x - y);
		mnd = min(mnd, x - y);
		for (int j = 0; j < 4; j++) ps.push_back({x + (j & 1), y + (j >> 1 & 1)});
	}
	sort(ps.begin(), ps.end());
	ps.erase(unique(ps.begin(), ps.end()), ps.end());
	sort(ps.begin() + 1, ps.end(), [&](auto a, auto b) {
		int dir = ccw(ps[0], a, b);
		return dir ? dir > 0 : a < b;
	});
	vector<P> h;
	for (auto p : ps) {
		while (h.size() >= 2 && ccw(h[h.size() - 2], h[h.size() - 1], p) <= 0) h.pop_back();
		h.push_back(p);
	}

	int ans = 0;
	for (int i = 0, j = h.size() - 1; i < h.size(); j = i++) {
		auto [x1, y1] = h[j];
		auto [x2, y2] = h[i];
		ans += max(abs(x2 - x1), abs(y2 - y1));
	}
	ans += (mxs == mns || mxd == mnd);
	cout << ans;

	return 0;
}
