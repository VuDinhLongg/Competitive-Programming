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
#define mxn 500'007

struct node{
	int r, b, p;
};

int n, k;
node a[mxn], b[mxn];

inline void solve(){
	cin >> n >> k;
	fo(i, 1, n) cin >> a[i].r;
	fo(i, 1, n) cin >> a[i].b;
	fo(i, 1, n) cin >> a[i].p;
	fo(i, 1, n) b[i] = a[i];
	sort(a+1, a+n+1, [](node &i, node &j){
		return i.r > j.r;
	});
	sort(b+1, b+n+1, [](node &i, node &j){
		return i.b > j.b;
	});
	int cur = 0;
	set<pair<int, int>> s;
	fo(i, 1, k){
		cur += b[i].p;
		s.insert({b[i].b, b[i].p});
	}
	int res = cur;
	fo(i, 1, k){
		if(!s.count({a[i].b, a[i].p})){
			cur -= s.begin()->second;
			s.erase(s.begin());
			cur += a[i].p;
		}else{
			s.erase({a[i].b, a[i].p});
		}
		mini(res, cur);
	}
	cout << res, el;
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; cin >> o;
	while(o --> 0) solve();
}
