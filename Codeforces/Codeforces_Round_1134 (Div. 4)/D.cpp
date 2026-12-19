#include<bits/stdc++.h>
using namespace std;
int n;
bool vis[30];
string s;
void solve()
{
	memset(vis, 0, sizeof(vis));
	cin >> n >> s;
	for (int i = 0;i < n / 2;i++)
	{
		char x = min(s[i], s[n - i - 1]);
		char y = max(s[i], s[n - i - 1]);
		for (char j = x;j < y;j++) vis[j - 'a'] = true;
	}
	int ans = 0;
	for (int i = 0;i < 26;i++) ans += vis[i];
	cout << ans << endl;
}
int main()
{
	int _;
	cin >> _;
	while (_--) solve();
	return 0;
}
/*