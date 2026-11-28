#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
	cin.tie(0) -> sync_with_stdio(0);

	int n;
	cin >> n;

	string st;
	cin >> st;

	for (auto ch : st) {
		if (ch == 'A') cout << "Alpha ";
		else if (ch == 'B') cout << "Bravo ";
		else cout << "Charlie ";
	}

	return 0;
}
