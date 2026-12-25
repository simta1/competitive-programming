#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n, m;
	cin >> n >> m;

	vector<vector<int>> adj(n + 1);
	while (m--) {
	    int u, v;
	    cin >> u >> v;
	    adj[u].push_back(v);
	    adj[v].push_back(u);
	}

	int a = n, b = 0, c = 0;
	vector<int> path;
	vector<int> state(n + 1);
	auto f = [&]() {
		if (a != c) return;
		assert(!path.empty());

		cout << path.size() << " " << a << "\n";
		for (auto e : path) cout << e << " ";
		cout << "\n";

		for (int i = 1; i <= n; i++) if (state[i] == 0) cout << i << " ";
		cout << "\n";
		for (int i = 1; i <= n; i++) if (state[i] == 2) cout << i << " ";
		exit(0);
	};
	
	auto dfs = [&](auto &&dfs, int cur, int par) -> void {
		--a;
		state[cur] = 1;
		path.push_back(cur);
		f();

		for (auto nxt : adj[cur]) if (nxt != par && !state[nxt]) {
			dfs(dfs, nxt, cur);
		}

		path.pop_back();
		state[cur] = 2;
		++c;
		f();
	};
	dfs(dfs, 1, -1);


	return 0;
}
