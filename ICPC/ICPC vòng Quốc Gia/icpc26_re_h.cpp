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
// #define int long long
#define mxn 1'000'007

int n, y[67];

inline void solve(){
	cin >> n;
	fo(i, 1, 10) cin >> y[i];
	int res = 0;
	fo(x3, 0, n) if(y[3] == -1 or x3 == y[3]){
		fo(x4, 0, n) if(y[4] == -1 or x4 == y[4]){
			fo(x6, 0, n) if(y[6] == -1 or x6 == y[6]){
				fo(x7, 0, n) if(y[7] == -1 or x7 == y[7]){
					fo(x8, 0, n) if(y[8] == -1 or x8 == y[8]){
						int s = (n * 5 - (x3 + x4 + x6 + x7 + x8) * 2);
						if(s < 0 or s & 1) continue;
						s /= 2;
						int x10 = s - (n * 2 - (x3 * 2 + x4 + x6));
						if(x10 < 0 or !(y[10] == -1 or y[10] == x10)) continue;
						int x2 = n - x10 - x8 - x6;
						if(x2 < 0 or !(y[2] == -1 or y[2] == x2)) continue;
						int x5 = n - x2 - x3 - x4;
						if(x5 < 0 or !(y[5] == -1 or y[5] == x5)) continue;
						int x9 = n - x5 - x7 - x8;
						if(x9 < 0 or !(y[9] == -1 or y[9] == x9)) continue;
						int x1 = n - x9 - x6 - x3;
						if(x1 < 0 or !(y[1] == -1 or y[1] == x1)) continue;
						++res;
					}
				}
			}
		}
	}
	cout << res, el;
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; cin >> o;
	while(o --> 0) solve();
}
