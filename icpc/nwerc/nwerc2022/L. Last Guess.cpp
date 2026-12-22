#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename F>
struct Dinic {
	struct Edge {
		int to, rev;
		F c, oc;
		F flow() { return max(oc - c, F(0)); }
	};
	vector<int> lvl, ptr, q;
	vector<vector<Edge>> adj;
	Dinic(int n) : lvl(n), ptr(n), q(n), adj(n) {} // 0-based
	void addEdge(int a, int b, F c, F rcap = 0) { // 양방향이면 rcap=c로 호출
		if (a == b) return; // self-loop는 최대유량에 영향 X
		adj[a].push_back({b, adj[b].size(), c, c});
		adj[b].push_back({a, adj[a].size() - 1, rcap, rcap});
	}
	F dfs(int cur, int t, F mn) {
		if (cur == t || !mn) return mn;
		for (int &i = ptr[cur]; i < adj[cur].size(); i++) {
			auto &e = adj[cur][i];
			if (lvl[e.to] != lvl[cur] + 1) continue;
			if (F f = dfs(e.to, t, min(mn, e.c))) {
				e.c -= f, adj[e.to][e.rev].c += f;
				return f;
			}
		}
		return 0;
	}
	template <bool scaling=false> F maxFlow(int s, int t) { // O(V^2 E) // max(cap)이 큰 경우 scaling=true가 빠름
		F res = 0; q[0] = s;
		for (int i = scaling ? 0 : 30; i < 31; i++) do {
			lvl = ptr = vector<int>(q.size());
			int qs = 0, qe = lvl[s] = 1;
			while (qs < qe && !lvl[t]) {
				int cur = q[qs++];
				for (Edge &e : adj[cur]) if (!lvl[e.to] && e.c >> (30 - i)) {
					q[qe++] = e.to, lvl[e.to] = lvl[cur] + 1;
				}
			}
			while (F f = dfs(s, t, numeric_limits<F>::max())) res += f;
		} while (lvl[t]);
		return res;
	}
	bool leftOfMinCut(int a) { return lvl[a] != 0; }
};
// vector<pair<int, int> ref;
// ref.emplace_back(u, graph.adj[u].size()); graph.addEdge(u, v);
// auto [u, idx] = ref[i]; cout << graph.adj[u][idx].flow() << "\n";

template <typename F>
struct CIR {
	int n;
	Dinic<F> dinic;
	vector<F> demand;
	CIR(int n) : n(n), dinic(n + 2), demand(n) {}
	vector<pair<int, int>> ref;
	int addEdge(int a, int b, F l, F r) {
		demand[a] += l;
		demand[b] -= l;
		if (r > l) {
			ref.emplace_back(a, dinic.adj[a].size());
			dinic.addEdge(a, b, r - l);
			return ref.size() - 1;
		}
		else return -1;
	}
	bool circulation() {
		int s2 = n, t2 = n + 1;
		F need = 0;
		for (int i = 0; i < n; i++) {
			if (demand[i] > 0) {
				need += demand[i];
				dinic.addEdge(i, t2, demand[i]);
			}
			else if (demand[i] < 0) dinic.addEdge(s2, i, -demand[i]);
		}
		return dinic.maxFlow(s2, t2) == need;
	}
	F lrflow(int s, int t) {
		int idx = dinic.adj[t].size();
		dinic.addEdge(t, s, numeric_limits<F>::max());
		if (!circulation()) return -1;
		auto &e = dinic.adj[t][idx];
		F base = e.flow();
		dinic.adj[s][e.rev].c = e.c = 0;
		return base + dinic.maxFlow(s, t);
	}
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int g, l;
	cin >> g >> l;

	int mn[26]{};
	vector<int> mx(26, l);
	vector<array<bool, 26>> no(l);
	string ans(l, 0);
	for (int i = 1; i < g; i++) {
		string s, t;
		cin >> s >> t;
		int cnt[26]{};
		bool black[26]{};
		for (int j = 0; j < l; j++) {
			int val = s[j] - 'a';
			if (t[j] != 'G') no[j][val] = 1;

			if (t[j] == 'B') {
				black[val] = 1;
			}
			else {
				++cnt[val];
				if (t[j] == 'G') ans[j] = s[j];
			}
		}
		for (int i = 0; i < 26; i++) {
			mn[i] = max(mn[i], cnt[i]);
			if (black[i]) mx[i] = cnt[i];
		}
	}

	int s = l + 26, t = l + 27;
	CIR<int> cir(t + 1);
	vector<array<int, 26>> ref(l);
	for (int i = 0; i < 26; i++) cir.addEdge(s, l + i, mn[i], mx[i]);
	for (int i = 0; i < l; i++) cir.addEdge(i, t, 1, 1);
	for (int i = 0; i < l; i++) {
		if (ans[i]) cir.addEdge(l + ans[i] - 'a', i, 1, 1);
		else {
			for (int j = 0; j < 26; j++) if (!no[i][j]) ref[i][j] = cir.addEdge(l + j, i, 0, 1);
		}
	}
	cir.lrflow(s, t);

	for (int i = 0; i < l; i++) if (!ans[i]) {
		int val = 0;
		for (int j = 0; j < 26; j++) if (!no[i][j]) {
			auto [u, idx] = cir.ref[ref[i][j]];
			if (cir.dinic.adj[u][idx].flow()) {
				val = j;
				break;
			}
		}
		ans[i] = char('a' + val);
	}
	cout << ans;

	return 0;
}
