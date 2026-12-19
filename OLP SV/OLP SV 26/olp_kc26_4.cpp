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

const int mod = 1e9 + 7;

int n, a[mxn];

bool stop(){
	fo(i, 1, n - 1) if(a[i + 1] % a[i]) return 0;
	return 1;
}

namespace sub1{
	bool check(){
		if(n > 3000) return 0;
		fo(i, 1, n) if(a[i] > 20) return 0;
		return 1;
	}
	void solve(){
		int res = 0;
		while(!stop()){
			++res;
			if(res & 1){
				for(int i = 1; i < n; i += 2){
					int g = gcd(a[i], a[i + 1]);
					int l = a[i] / g * a[i + 1];
					a[i] = g;
					a[i + 1] = l;
				}
			}else{
				for(int i = 2; i < n; i += 2){
					int g = gcd(a[i], a[i + 1]);
					int l = a[i] / g * a[i + 1];
					a[i] = g;
					a[i + 1] = l;
				}
			}
		}
		cout << res << ' ';
		int sum = 0;
		fo(i, 1, n) sum += a[i];
		cout << sum % mod;
	}
}

namespace sub2{
	bool check(){
		return n <= 100;
	}
	void solve(){
		int res = 0;
		while(!stop()){
			++res;
			if(res & 1){
				for(int i = 1; i < n; i += 2){
					int g = gcd(a[i], a[i + 1]);
					int l = a[i] / g * a[i + 1];
					a[i] = g;
					a[i + 1] = l;
				}
			}else{
				for(int i = 2; i < n; i += 2){
					int g = gcd(a[i], a[i + 1]);
					int l = a[i] / g * a[i + 1];
					a[i] = g;
					a[i + 1] = l;
				}
			}
		}
		cout << res << ' ';
		int sum = 0;
		fo(i, 1, n) sum += a[i];
		cout << sum % mod;
	}
}

namespace sub3{
	bool check(){
		return 1;
	}
	void solve(){
		
	}
}

inline void solve(){
	cin >> n;
	fo(i, 1, n) cin >> a[i];
	if(sub1::check()) sub1::solve();
	else if(sub2::check()) sub2::solve();
	else sub3::solve();
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; ///cin >> o;
	while(o --> 0) solve();
}
