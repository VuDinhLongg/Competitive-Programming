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
#define mxn 1'000'007

int n, m, k;
vector<int> row[mxn];

int get(int r, int c){
	int pos = lower_bound(all(row[r]), c) - begin(row[r]);
	return (len(row[r]) - 1) - pos + 1;
}

inline void solve(){
	cin >> n >> m >> k;
	rep(i, k){
		int x, y; cin >> x >> y;
		row[x].push_back(y);
	}
	fo(i, 1, n) sort(all(row[i]));
	string res = "";
	int cur = 0, r = 1, c = 1;
	rep(o, n + m){
		if(r <= n and cur + get(r, c) <= (k + 1) / 2){
			cur += get(r, c);
			res.push_back('D');
			++r;
		}else{
			res.push_back('R');
			++c;
		}
	}
	cout << res;
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; ///cin >> o;
	while(o --> 0) solve();
}
