#include <bits/stdc++.h>
using namespace std;

template<class X> using max_heap = priority_queue<X, vector<X>, less<X>>;
template<class X> using min_heap = priority_queue<X, vector<X>, greater<X>>;
template<class X, class Y> bool maxi(X &x, const Y &y){ return x < y ? x = y, 1 : 0; }
template<class X, class Y> bool mini(X &x, const Y &y){ return x > y ? x = y, 1 : 0; }

#define el cout << '\n'
#define rep(i, n) fo(i, 0, (n) - 1)
#define fo(i, a, b) for(int i=(a); i<=(b); ++i)
#define fd(i, a, b) for(int i=(a); i>=(b); --i)
#define ret(x) return void(cout << (x) << '\n')
#define all(x) begin(x),end(x)
#define len(x) (int)(x).size()
#define int long long
#define mxn 200'007

int n, k, a[mxn], f[mxn], t[mxn], p[mxn], dp[mxn];
string s;

bool check(int sum){
	int j = 1;
	deque<int> dq;
	dq.push_back(dp[0]);
	int idx = 1;
	fo(i, 1, n){
		while(f[i] - f[j - 1] > sum) ++j;
		if(j > p[i]){
			dp[i] = 1e18;
		}else{
			// [j - 1, p[i] - 1]
			while(idx <= p[i] - 1){
				while(len(dq) and dp[idx] < dp[dq.back()]) dq.pop_back();
				dq.push_back(idx);
				++idx;
			}
			while(len(dq) and dq.front() < j - 1) dq.pop_front();
			dp[i] = dp[dq.front()] + 1;
		}
	}
	return dp[n] <= k;
}

inline void solve(){
	cin >> n >> k;
	fo(i, 1, n) cin >> a[i];
	fo(i, 1, n){
		f[i] = f[i - 1] + a[i];
	}
	cin >> s; s = " " + s;
	int last = 0;
	fo(i, 1, n){
		if(s[i] == '1') last = i;
		p[i] = last;
	}
	int l = 0, r = f[n];
	while(r - l > 1){
		int mid = l + r >> 1;
		if(check(mid)) r = mid;
		else l = mid;
	}
	cout << r;
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; ///cin >> o;
	while(o --> 0) solve();
}
