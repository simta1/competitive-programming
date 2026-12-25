#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n, a, b, da, db;
		cin >> n >> a >> b >> da >> db;

		vector<vector<int>> adj(n + 1);
		for (int i = 1; i < n; i++) {
		    int u, v;
		    cin >> u >> v;
		    adj[u].push_back(v);
		    adj[v].push_back(u);
		}

		auto bfs = [&](int s) {
			vector<int> dist(n + 1, -1), p(n + 1, -1);
			dist[s] = 0;
			queue<int> q;
			q.push(s);
			while (!q.empty()) {
				auto cur = q.front();
				q.pop();
				for (auto nxt : adj[cur]) if (!~dist[nxt]) {
					dist[nxt] = dist[cur] + 1;
					p[nxt] = cur;
					q.push(nxt);
				}
			}
			return pair{dist, p};
		};

		auto d1 = bfs(1).first;
		int x = max_element(d1.begin(), d1.end()) - d1.begin();
		auto dx = bfs(x).first;
		int y = max_element(dx.begin(), dx.end()) - dx.begin();
		int D = dx[y];
		// cout << D << "::\n";

		if ([&]() {
			if (bfs(a).first[b] <= da) return true;
			return !(min(D, db) >= 2 * da + 1);
		}()) cout << "Alice\n";
		else cout << "Bob\n";
	}

	return 0;
}
