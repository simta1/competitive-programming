#include <bits/stdc++.h>
using namespace std;
using ll = long long;

template <typename C, typename F>
struct Graph {
	struct Edge {
		int to, rev;
		F c, oc;
		C cost;
		int from;
	};
	vector<vector<Edge>> adj;
	C DIST_INF = numeric_limits<C>::max();
	Graph(int n) : adj(n) {} // 0-based
	void addEdge(int a, int b, C cost, F c) {
		if (a == b) return;
		adj[a].push_back({b, adj[b].size(), c, c, cost, a});
		adj[b].push_back({a, adj[a].size() - 1, 0, 0, -cost, b});
	}
	pair<C, F> mcmf(int s, int t, F targetFlow = numeric_limits<F>::max()) { // O(VEf) // average O(Ef)
		C minCost = 0;
		F maxFlow = 0;
		vector<Edge *> pedge(adj.size());
		vector<C> dist(adj.size());
		vector<bool> inq(adj.size());
		while (maxFlow < targetFlow) {
			fill(dist.begin(), dist.end(), DIST_INF);
			dist[s] = 0;
			queue<int> q;
			q.push(s);
			inq[s] = true;
			while (!q.empty()) {
				int cur = q.front();
				q.pop();
				inq[cur] = false;
				for (auto &e : adj[cur]) if (e.c && dist[e.to] > dist[cur] + e.cost) {
					dist[e.to] = dist[cur] + e.cost;
					pedge[e.to] = &e;
					if (!inq[e.to]) {
						q.push(e.to);
						inq[e.to] = true;
					}
				}
			}
			if (dist[t] == DIST_INF) break;
			F f = targetFlow - maxFlow;
			for (Edge *e = pedge[t]; e; e = pedge[e->from]) f = min(f, e->c);
			for (Edge *e = pedge[t]; e; e = pedge[e->from]) {
				e->c -= f;
				adj[e->to][e->rev].c += f;
			}
			minCost += f * dist[t];
			maxFlow += f;
		}
		return {minCost, maxFlow};
	}
};

struct DSU {
	vector<int> p;
	int cnt;
	DSU(int n) : p(n), cnt(n) {
		iota(p.begin(), p.end(), 0);
	}
	int find(int a) {
		return a == p[a] ? a : p[a] = find(p[a]);
	}
	void merge(int a, int b) {
		a = find(a), b = find(b);
		if (a == b) return;
		--cnt;
		p[a] = b;
	}
};

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int TC;
	for (cin >> TC; TC--;) {
		int n;
		cin >> n;

		constexpr int INF = 1e4;
		int s = 0, t = n + 1, h = n + 2;
		Graph<int, int> graph(h + 1);
		vector<int> indeg(n + 1);
		DSU dsu(n);
		for (int i = 1; i <= n; i++) {
			int u, v;
			cin >> u >> v;
			dsu.merge(i - 1, u - 1);
			dsu.merge(i - 1, v - 1);
			graph.addEdge(i, u, 1, INF);
			graph.addEdge(i, v, 1, INF);
			++indeg[u];
			++indeg[v];
		}

		if (dsu.cnt > 1) {
			cout << "-1\n";
			continue;
		}

		for (int i = 1; i <= n; i++) graph.addEdge(i, h, 0, 1);
		graph.addEdge(h, 1, 0, 1);

		int f = 0;
		for (int i = 1; i <= n; i++) {
			if (indeg[i] > 2) {
				f += indeg[i] - 2;
				graph.addEdge(s, i, 0, indeg[i] - 2);
			}
			else if (indeg[i] < 2) {
				graph.addEdge(i, t, 0, 2 - indeg[i]);
			}
		}
		auto [mc, mf] = graph.mcmf(s, t, f);
		if (mf < f) cout << "-1\n";
		else cout << 2 * n + mc << "\n";
	}

	return 0;
}
