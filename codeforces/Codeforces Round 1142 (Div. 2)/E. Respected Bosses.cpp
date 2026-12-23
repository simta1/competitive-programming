#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n;
		cin >> n;

		vector<int> v(n + 1);
		for (int i = 1; i <= n; i++) cin >> v[i];

		vector<vector<int>> adj(n + 1);
		for (int i = 1; i < n; i++) {
		    int u, v;
		    cin >> u >> v;
		    adj[u].push_back(v);
		    adj[v].push_back(u);
		}

		if (n == 1) {
			if (v[1] == 1) cout << "1\n";
			else cout << "-1\n";
			continue;
		}

		int root = max_element(v.begin(), v.end()) - v.begin();
		int mx = v[root];
		for (int i = 1; i <= n; i++) {
			if (adj[i].size() == 1 && v[i] == mx) root = i;
		}

		bool flag = 1;
		vector<bool> ismx(n + 1);
		ismx[root] = 1;
		auto dfs = [&](auto &&dfs, int cur, int par) -> void {
			bool isleaf = 1;
			for (auto nxt : adj[cur]) if (nxt != par) {
				isleaf = 0;
				if (v[cur] == v[nxt]) ;
				else if (v[cur] - 1 == v[nxt]) ismx[nxt] = 1;
				else flag = 0;
				dfs(dfs, nxt, cur);
			}
			if (isleaf && !ismx[cur]) flag = 0;
		};
		dfs(dfs, root, -1);

		int cnt = 0;
		for (int i = 1; i <= n; i++) cnt += ismx[i];

		if (!flag || cnt != mx) {
			cout << "-1\n";
			continue;
		}

		int l = 1, r = n;
		vector<int> ans(n + 1);
		auto f = [&](auto &&f, int cur, int par) -> void {
			if (ismx[cur]) ans[cur] = r--;
			else ans[cur] = l++;
			for (auto nxt : adj[cur]) if (nxt != par) f(f, nxt, cur);
		};
		f(f, root, -1);

		for (int i = 1; i <= n; i++) cout << ans[i] << " ";
		cout << "\n";
	}

	return 0;
}
