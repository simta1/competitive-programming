#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int qry(const string &st) {
	cout << "? " << st << endl;
	int res;
	cin >> res;
	return res;
}

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	constexpr int K = 80;

	int x;
	cin >> x;

	for (int i = 0; i < K; i++) {
		if (qry("right")) qry("flip");
	}
	qry("right");
	for (int i = 0; i < K; i++) {
		if (!qry("left")) qry("flip");
		else {
			cout << "! " << i << endl;
			return 0;
		}
	}

	array<bool, K> a{};
	vector<int> v;
	for (int i = 0; i < K; i++) {
		a[i] = rand() & 1;
		if (qry("right") != a[i]) qry("flip");
		v.push_back(a[i]);
	}

	auto check = [&]() {
		for (int i = 0; i < K; i++) {
			if (a[K - 1 - i] != v[v.size() - 1 - i]) return false;
		}
		return true;
	};

	for (int ans = 1; ; ans++) {
		v.push_back(qry("right"));
		if (check()) {
			cout << "! " << ans << endl;
			return 0;
		}
	}

	return 0;
}
