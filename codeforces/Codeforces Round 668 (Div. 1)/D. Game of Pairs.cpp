#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	if (~n & 1) {
		cout << "First\n";
		for (int i = 1; i <= n; i++) cout << i << " ";
		for (int i = 1; i <= n; i++) cout << i << " ";
	}
	else {
		cout << "Second" << endl;
		vector<pair<int, int>> v(n + 1, {-1, -1});
		for (int i = 1; i <= 2 * n; i++) {
			int x;
			cin >> x;
			if (!~v[x].first) v[x].first = i;
			else v[x].second = i;
		}

		vector<int> adj(2 * n + 1);
		for (int i = 1; i <= n; i++) {
			auto [a, b] = v[i];
			adj[a] = b;
			adj[b] = a;
		}

		auto adj2 = [&](int x) {
			return x <= n ? x + n : x - n;
		};

		ll sum = 0;
		vector<int> used(2 * n + 1, -1);
		for (int i = 1; i <= 2 * n; i++) if (!~used[i]) {
			int cur = i;
			do {
				sum += cur;
				used[cur] = 1;
				used[adj[cur]] = 0;
				cur = adj2(adj[cur]);
			} while (cur != i);
		}

		if (sum % (2 * n)) {
			for (int i = 1; i <= 2 * n; i++) used[i] ^= 1;
		}

		for (int i = 1; i <= 2 * n; i++) if (used[i]) cout << i << " ";
	}

	return 0;
}
