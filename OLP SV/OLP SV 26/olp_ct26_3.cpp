// Subtask 1 + 2 (60%)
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
#define mxn 100'007

int n, d, g, r, q, x[mxn], gr;

namespace sub1{
	bool check(){
		return n * q <= 2e7;
	}
	void solve(){
		while(q--){
			int s; cin >> s;
			fo(i, 1, n){
				s += x[i];
				if(i < n and s % gr >= g) s += gr - (s % gr);
			}
			cout << s << ' ';
		}
	}
}

namespace sub2{
	bool check(){
		return gr <= 1e2;
	}
	int ans[100];
	void solve(){
		rep(o, gr){
			int s = o;
			fo(i, 1, n){
				s += x[i];
				if(i < n and s % gr >= g) s += gr - (s % gr);
			}
			ans[o] = s;
		}
		while(q--){
			int s; cin >> s;
			int res = ans[s % gr];
			int add = s / gr * gr;
			cout << res + add << ' ';
		}
	}
}

namespace sub3{
	bool check(){
		return gr <= 1e5;
	}
	void solve(){
		
	}
}

namespace sub4{
	bool check(){
		return 1;
	}
	void solve(){
		
	}
}

inline void solve(){
	cin >> n >> d >> g >> r >> q;
	gr = g + r;
	fo(i, 1, n) cin >> x[i];
	x[++n] = d;
	fd(i, n, 1) x[i] -= x[i - 1];
	if(sub1::check()) sub1::solve();
	else if(sub2::check()) sub2::solve();
	else if(sub3::check()) sub3::solve();
	else sub4::solve();
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; ///cin >> o;
	while(o --> 0) solve();
}
