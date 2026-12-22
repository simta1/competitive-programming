#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n, w;
	cin >> n >> w;

	vector<string> v(n);
	for (auto &e : v) cin >> e;
	
	vector<int> dp(n), p(n, -1);
	auto check = [&](int x) {
		fill(dp.begin(), dp.end(), 1e9);
		fill(p.begin(), p.end(), -1);
		for (int i = 0, mx = 0; i < x; i++) {
			mx = max<int>(mx, v[i].size());
			dp[i] = mx;
		}
		for (int i = x; i < n; i++) {
			int mx = 0;
			for (int j = i; j >= i - x + 1; j--) {
				mx = max<int>(mx, v[j].size());
				int ndp = dp[j - 1] + 1 + mx;
				if (dp[i] > ndp) {
					dp[i] = ndp;
					p[i] = j - 1;
				}
			}
		}
		return dp[n - 1] <= w;
	};

	int lo = 0, hi = n;
	while (lo + 1 < hi) {
		int mid = lo + hi >> 1;
		if (check(mid)) hi = mid;
		else lo = mid;
	}

	assert(check(hi));
	int cur = n - 1;
	vector<vector<string>> ans;
	vector<int> lens;
	while (~cur) {
		int prv = p[cur];
		vector<string> tmp;
		int mx = 0;
		for (int i = prv + 1; i <= cur; i++) {
			tmp.push_back(v[i]);
			mx = max<int>(mx, v[i].size());
		}
		lens.push_back(mx);
		ans.push_back(tmp);
		cur = prv;
	}

	reverse(lens.begin(), lens.end());
	reverse(ans.begin(), ans.end());

	vector<string> ansst(hi);
	for (int j = 0; j < lens.size(); j++) {
		for (int i = 0; i < ans[j].size(); i++) {
			string &st = ans[j][i];
			ansst[i] += st + string(lens[j] - st.size() + 1, ' ');
		}
		for (int i = ans[j].size(); i < hi; i++) ansst[i] += string(lens[j] + 1, ' ');
	}

	cout << hi << " " << lens.size() << "\n";
	for (auto &e : lens) cout << e << " "; cout << "\n";
	for (int i = 0; i < hi; i++) cout << ansst[i] << "\n";

	return 0;
}
