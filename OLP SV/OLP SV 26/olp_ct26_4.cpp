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
#define mxn 50'007

const int mod = 1e9 + 7;

struct query{
	int o, x, y; char c;
};

struct node{
	int f[7][7];
	node(){
		memset(f, 0, sizeof(f));
	}
};

int n, m, q;
string s, t;
vector<query> queries;

namespace sub1{
	bool check(){
		return n <= 5000 and q <= 5000;
	}
	int dp[mxn][7];
	void solve(){
		for(auto &[o, x, y, c] : queries){
			if(o == 1){
				s[x] = c;
			}else if(o == 2){
				reverse(begin(s) + x, begin(s) + y + 1);
			}else{
				fo(i, 0, n){
					dp[i][0] = 1;
					fo(j, 1, m) dp[i][j] = 0;
				}
				fo(i, x, y){
					fo(j, 1, m) dp[i][j] = dp[i - 1][j];
					fo(j, 1, m) if(s[i] == t[j]){
						dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % mod;
					}
				}
				cout << dp[y][m], el;
			}
		}
	}
}

namespace sub2{
	bool check(){
		for(auto &[o, x, y, c] : queries) if(o == 2) return 0;
		return 1;
	}
	node seg[mxn * 4];
	node merge(const node &l, const node &r){
		node o;
		fo(i, 1, m) fo(j, i, m){
			o.f[i][j] = (l.f[i][j] + r.f[i][j]) % mod;
			fo(mid, i, j - 1){
				o.f[i][j] = (o.f[i][j] + l.f[i][mid] * r.f[mid + 1][j] % mod) % mod;
			}
		}
		return o;
	}
	void upd(int id, int l, int r, int i, char c){
		if(l == r){
			seg[id] = node();
			fo(j, 1, m) if(c == t[j]){
				seg[id].f[j][j] = 1;
			}
			return;
		}
		int mid = l + r >> 1;
		if(i <= mid) upd(id * 2, l, mid, i, c);
		else upd(id * 2 + 1, mid + 1, r, i, c);
		seg[id] = merge(seg[id * 2], seg[id * 2 + 1]);
	}
	node get(int id, int l, int r, int u, int v){
		if(r < u or v < l) return node();
		if(u <= l and r <= v) return seg[id];
		int mid = l + r >> 1;
		return merge(get(id * 2, l, mid, u, v), get(id * 2 + 1, mid + 1, r, u, v));
	}
	void solve(){
		fo(i, 1, n) upd(1, 1, n, i, s[i]);
		for(auto &[o, x, y, c] : queries){
			if(o == 1){
				upd(1, 1, n, x, c);
				s[x] = c;
			}else{
				node ans = get(1, 1, n, x, y);
				cout << ans.f[1][m], el;
			}
		}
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
	cin >> n >> m >> s >> t >> q;
	s = " " + s;
	t = " " + t;
	rep(i, q){
		int o; cin >> o;
		if(o == 1){
			int i; char c; cin >> i >> c;
			queries.push_back({o, i, 0, c});
		}else{
			int l, r; cin >> l >> r;
			queries.push_back({o, l, r, 0});
		}
	}
	if(sub1::check()) sub1::solve();
	else if(sub2::check()) sub2::solve();
	else sub3::solve();
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; ///cin >> o;
	while(o --> 0) solve();
}
