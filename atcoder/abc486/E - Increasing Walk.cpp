#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n, m;
		cin >> n >> m;

		vector<array<int, 3>> edges(m);
		for (auto &[w, u, v] : edges) cin >> u >> v >> w;
		sort(edges.begin(), edges.end());

		vector<ll> dp(n + 1);
		vector<ll> tmp(n + 1);
		for (int i = 0, j = 0; i < edges.size(); i = j) {
			while (j < edges.size() && edges[i][0] == edges[j][0]) ++j;

			for (int k = i; k < j; k++) {
				auto [w, u, v] = edges[k];
				tmp[u] = dp[u];
				tmp[v] = dp[v];
			}

			for (int k = i; k < j; k++) {
				auto [w, u, v] = edges[k];
				dp[u] = max(dp[u], tmp[v] + w);
				dp[v] = max(dp[v], tmp[u] + w);
			}
		}
		cout << *max_element(dp.begin(), dp.end()) << "\n";
	}

	return 0;
}
