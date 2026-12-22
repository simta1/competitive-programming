#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	vector<vector<int>> adj(n + 1);
	for (int i = 1; i < n; i++) {
	    int u, v;
	    cin >> u >> v;
	    adj[u].push_back(v);
	    adj[v].push_back(u);
	}

	vector<deque<int>> dqs(n + 1);
	auto dfs = [&](auto &&dfs, int cur, int par) -> void {
		int a = 0, b = 0;
		for (auto nxt : adj[cur]) if (nxt != par) {
			dfs(dfs, nxt, cur);
			if (!a) a = nxt;
			else b = nxt;
		}
		if (dqs[a].size() > dqs[b].size()) swap(a, b);
		int mnh = dqs[a].size();
		if (mnh + 1 < dqs[b].size()) dqs[b].resize(mnh + 1);
		swap(dqs[cur], dqs[b]);
		for (int i = 0; i < mnh; i++) dqs[cur][i] += dqs[a][i];
		dqs[cur].push_front(1);
	};
	dfs(dfs, 1, -1);

	int ans = 0;
	for (auto e : dqs[1]) ans += e;
	cout << n - ans;

	return 0;
}
