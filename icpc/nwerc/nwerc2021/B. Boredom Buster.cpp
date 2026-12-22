#include <bits/stdc++.h>
using namespace std;
using ll = long long;

pair<int, int> qry(int i, int j) {
	cout << "? " << i + 1 << " " << j + 1 << endl;
	int a, b;
	cin >> a >> b;
	return {a, b};
}

struct Edge {
	int i, j, a, b;
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	vector<int> ans(n);
	vector<vector<int>> adj(n / 2 + 1);
	vector<Edge> edges;
	for (int i = 0; i < n; i += 2) {
		auto [a, b] = qry(i, i + 1);
		if (a == b) ans[i] = ans[i + 1] = a;
		else {
			edges.push_back({i, i + 1, a, b});
			int eid = edges.size() - 1;
			adj[a].push_back(eid);
			adj[b].push_back(eid);
		}
	}

	vector<Edge> len1;
	vector<bool> visited(edges.size());
	int tmp = edges.size();
	for (int s = 0; s < tmp; s++) if (!visited[s]) {
		vector<int> path;
		path.push_back(s);
		visited[s] = 1;
		int cur = edges[s].a;
		while (1) {
			bool flag = 0;
			for (auto eid : adj[cur]) if (!visited[eid]) {
				flag = 1;
				path.push_back(eid);
				visited[eid] = 1;
				cur = cur ^ edges[eid].a ^ edges[eid].b;
			}
			if (!flag) break;
		}

		while (path.size() >= 2) {
			auto [i1, j1, a1, b1] = edges[path.back()];
			path.pop_back();
			auto [i2, j2, a2, b2] = edges[path.back()];
			path.pop_back();
			int x = a1, y = b1;
			if (x != a2 && x != b2) swap(x, y);
			int z = a2 ^ b2 ^ x;
			// (x, y), (x, z)
			int i = rand() & 1 ? i1 : j1;
			int j = rand() & 1 ? i2 : j2;
			auto [a, b] = qry(i, j);
			if (a == b) {
				ans[i] = ans[j] = a;
				ans[i1 ^ j1 ^ i] = x ^ y ^ a;
				ans[i2 ^ j2 ^ j] = x ^ z ^ b;
			}
			else if (y == z) {
				edges.push_back({i, j, x, y});
				path.push_back(edges.size() - 1);
				edges.push_back({i1 ^ j1 ^ i, i2 ^ j2 ^ j, x, y});
				path.push_back(edges.size() - 1);
			}
			else {
				if (a == z || b == y) swap(a, b);

				if (a == x && b == z) {
					ans[i1 ^ j1 ^ i] = y;
					ans[i2 ^ j2 ^ j] = x;
					edges.push_back({i, j, x, z});
					path.push_back(edges.size() - 1);
				}
				else if (a == y && b == x) {
					ans[i1 ^ j1 ^ i] = x;
					ans[i2 ^ j2 ^ j] = z;
					len1.push_back({i, j, x, y});
				}
				else {
					ans[i1 ^ j1 ^ i] = x;
					ans[i2 ^ j2 ^ j] = x;
					edges.push_back({i, j, y, z});
					path.push_back(edges.size() - 1);
				}
			}
		}

		if (path.size() == 1) len1.push_back(edges[path[0]]);
	}

	while (len1.size() >= 2) {
		auto [i1, j1, a1, b1] = len1.back();
		len1.pop_back();
		auto [i2, j2, a2, b2] = len1.back();
		len1.pop_back();

		int i = rand() & 1 ? i1 : j1;
		int j = rand() & 1 ? i2 : j2;
		auto [a, b] = qry(i, j);
		if (a == b) {
			ans[i] = ans[j] = a;
			ans[i1 ^ j1 ^ i] = a1 ^ b1 ^ a;
			ans[i2 ^ j2 ^ j] = a2 ^ b2 ^ b;
		}
		else if (a1 == a2 && b1 == b2 || a1 == b2 && b1 == a2) {
			len1.push_back({i, j, a1, b1});
			len1.push_back({i1 ^ j1 ^ i, i2 ^ j2 ^ j, a1, b1});
		}
		else {
			if (a1 != a && b1 != a || a2 != b && b2 != b) swap(a, b);
			len1.push_back({i, j, a, b});
			ans[i1 ^ j1 ^ i] = a1 ^ b1 ^ a;
			ans[i2 ^ j2 ^ j] = a2 ^ b2 ^ b;
		}
	}
	if (!len1.empty()) {
		auto [i, j, a, b] = len1.back();
		int k = find(ans.begin(), ans.end(), a) - ans.begin();
		while (1) {
			auto [a2, b2] = qry(i, k);
			if (a2 == b2) {
				ans[i] = ans[k] = a;
				ans[j] = b;
				break;
			}
			swap(j, k);
		}
	}

	cout << "! ";
	for (auto e : ans) cout << e << " ";
	cout << endl;

	return 0;
}
