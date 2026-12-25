#include <bits/stdc++.h>
using namespace std;
using ll = long long;

auto bimatch(int n1, int n2, const vector<vector<int>> &adj) { // O(E sqrt(V)) // 0-based
	vector<int> ml(n1, -1), mr(n2, -1), lvl(n1), ptr(n1);
	auto bfs = [&]() -> bool {
		queue<int> q;
		for (int l = 0; l < n1; l++) {
			if (!~ml[l]) {
				lvl[l] = 0;
				q.push(l);
			}
			else lvl[l] = -1;
		}
		bool flag = false;
		while (!q.empty()) {
			int l = q.front();
			q.pop();
			for (auto r : adj[l]) {
				if (!~mr[r]) flag = true;
				else if (!~lvl[mr[r]]) {
					lvl[mr[r]] = lvl[l] + 1;
					q.push(mr[r]);
				}
			}
		}
		return flag;
	};
	auto dfs = [&](auto &&dfs, int l) -> bool {
		for (int &i = ptr[l]; i < adj[l].size(); i++) {
			int r = adj[l][i];
			if (!~mr[r] || lvl[mr[r]] == lvl[l] + 1 && dfs(dfs, mr[r])) {
				ml[l] = r;
				mr[r] = l;
				return true;
			}
		}
		return false;
	};
	int res = 0;
	while (bfs()) {
		fill(ptr.begin(), ptr.end(), 0);
		for (int l = 0; l < n1; l++) res += (!~ml[l] && dfs(dfs, l));
	}
	return tuple{res, ml, mr};
}

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n, m;
	cin >> n >> m;

	vector<string> v(n);
	for (auto &st : v) cin >> st;

	auto f = [&](int i, int j) {
		return m * i + j;
	};
	vector<array<int, 2>> mp(n * m, {-1, -1});
	int sz[2]{};
	auto g = [&](int x, int dir) {
		if (!~mp[x][dir]) mp[x][dir] = sz[dir]++;
		return mp[x][dir];
	};

	for (int i = 0; i < n; i++) {
		for (int j = 1; j < m; j++) {
			if (v[i][j - 1] == '#' && v[i][j] == '#') {
				int x = f(i, j - 1);
				g(x, 0);
			}
		}
	}

	for (int i = 1; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (v[i - 1][j] == '#' && v[i][j] == '#') {
				int x = f(i - 1, j);
				g(x, 1);
			}
		}
	}

	int n1 = sz[1], n2 = sz[0];
	vector<vector<int>> adj(n1);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (v[i][j] == '.') continue;
			vector<int> ver, hor;
			if (i && v[i - 1][j] == '#') {
				ver.push_back(g(f(i - 1, j), 1));
			}
			if (i + 1 < n && v[i + 1][j] == '#') {
				ver.push_back(g(f(i, j), 1));
			}
			if (j && v[i][j - 1] == '#') {
				hor.push_back(g(f(i, j - 1), 0));
			}
			if (j + 1 < m && v[i][j + 1] == '#') {
				hor.push_back(g(f(i, j), 0));
			}

			for (auto a : ver) {
				for (auto b : hor) {
					adj[a].push_back(b);
				}
			}
		}
	}

	int ans = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			ans += v[i][j] == '#';
		}
	}
	cout << ans - n1 - n2 + get<0>(bimatch(n1, n2, adj));
	return 0;
}
