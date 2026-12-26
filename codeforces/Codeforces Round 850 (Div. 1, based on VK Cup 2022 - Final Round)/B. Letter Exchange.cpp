#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	string win = "win";

	int TC;
	for (cin >> TC; TC--;) {
		int n;
		cin >> n;

		vector<int> idxes[3][3];
		for (int i = 0; i < n; i++) {
			string st;
			cin >> st;
			int cnt[3]{};
			for (auto ch : st) ++cnt[win.find(ch)];
			int mn = min_element(cnt, cnt + 3) - cnt;
			int mx = max_element(cnt, cnt + 3) - cnt;
			int mm = 3 ^ mn ^ mx;
			if (cnt[mx] == 3) {
				idxes[mx][mm].push_back(i);
				idxes[mx][mn].push_back(i);
			}
			else if (cnt[mx] == 2) {
				idxes[mx][mn].push_back(i);
			}
		}

		vector<array<int, 4>> ans;
		for (int ch1 = 0; ch1 < 3; ch1++) {
			for (int ch2 = 0; ch2 < 3; ch2++) {
				while (!idxes[ch1][ch2].empty() && !idxes[ch2][ch1].empty()) {
					auto i = idxes[ch1][ch2].back();
					idxes[ch1][ch2].pop_back();
					auto j = idxes[ch2][ch1].back();
					idxes[ch2][ch1].pop_back();
					ans.push_back({i, ch1, j, ch2});
				}
			}
		}

		while (!idxes[0][1].empty()) {
			int i = idxes[0][1].back();
			int j = idxes[1][2].back();
			int k = idxes[2][0].back();
			idxes[0][1].pop_back();
			idxes[1][2].pop_back();
			idxes[2][0].pop_back();
			ans.push_back({i, 0, j, 1});
			ans.push_back({j, 0, k, 2});
		}
		while (!idxes[1][0].empty()) {
			int i = idxes[0][2].back();
			int j = idxes[1][0].back();
			int k = idxes[2][1].back();
			idxes[0][2].pop_back();
			idxes[1][0].pop_back();
			idxes[2][1].pop_back();
			ans.push_back({k, 2, i, 0});
			ans.push_back({k, 0, j, 1});
		}

		cout << ans.size() << "\n";
		for (auto [i, a, j, b] : ans) {
			cout << i + 1 << " " << win[a] << " " << j + 1 << " " << win[b] << "\n";
		}
	}

	return 0;
}
