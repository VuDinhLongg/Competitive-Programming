// 68/100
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

int n, m, k, s[1005][1005], row[1005][1005], col[1005][1005];
char a[1005][1005];

int sum(int x1, int y1, int x2, int y2){
	return s[x2][y2] - s[x1 - 1][y2] - s[x2][y1 - 1] + s[x1 - 1][y1 - 1];
}

int sumR(int r, int c1, int c2){
	return row[r][c2] - row[r][c1 - 1];
}

int sumC(int c, int r1, int r2){
	return col[c][r2] - col[c][r1 - 1];
}

namespace sub1{
	bool check(){
		return n <= 30 and m <= 30;
	}
	bool valid(int x1, int y1, int x2, int y2){
		if(sum(x1, y1, x2, y2) != k) return 0;
		fo(r, x1, x2) if(sumR(r, y1, y2) > 1) return 0;
		fo(c, y1, y2) if(sumC(c, x1, x2) > 1) return 0;
		return 1;
	}
	void solve(){
		int res = -1;
		fo(x1, 1, n) fo(x2, x1, n){
			fo(y1, 1, m) fo(y2, y1, m){
				if(valid(x1, y1, x2, y2)){
					maxi(res, (x2 - x1 + 1) * (y2 - y1 + 1));
				}
			}
		}
		cout << res;
	}
}

namespace sub2{
	bool check(){
		return n == 1 or m == 1;
	}
	int f[mxn];
	void solve(){
		if(k > 1) ret(-1);
		vector<int> v;
		fo(i, 1, n) fo(j, 1, m) v.push_back(a[i][j] - '0');
		int len = n * m;
		fo(i, 1, len) f[i] = f[i - 1] + v[i - 1];
		int res = -1;
		fo(i, 1, len){
			int l = 0, r = i + 1;
			while(r - l > 1){
				int mid = l + r >> 1;
				if(f[i] - f[mid - 1] <= k) r = mid;
				else l = mid;
			}
			if(r <= i and f[i] - f[r - 1] == k){
				maxi(res, i - r + 1);
			}
		}
		cout << res;
	}
}

namespace sub3{
	bool check(){
		return k == 0;
	}
	void solve(){
		int res = -1;
		fo(i, 1, n){
			vector<int> v(m + 5);
			fo(j, 1, m){
				int l = 0, r = i + 1;
				while(r - l > 1){
					int mid = l + r >> 1;
					if(sumC(j, mid, i) == 0) r = mid;
					else l = mid;
				}
				v[j] = i - r + 1;
			}
			vector<int> L(m + 5), R(m + 5);
			{
				stack<int> st;
				fo(j, 1, m){
					while(len(st) and v[st.top()] >= v[j]) st.pop();
					L[j] = (len(st) ? st.top() : 0);
					st.push(j);
				}
			}
			{
				stack<int> st;
				fd(j, m, 1){
					while(len(st) and v[st.top()] >= v[j]) st.pop();
					R[j] = (len(st) ? st.top() : m + 1);
					st.push(j);
				}
			}
			fo(j, 1, m) if(v[j] > 0){
				int lo = L[j] + 1;
				int hi = R[j] - 1;
				maxi(res, v[j] * (hi - lo + 1));
			}
		}
		cout << res;
	}
}

namespace sub4{
	bool check(){
		return k == 1;
	}
	void solve(){
		int res = -1;
		fo(i, 1, n){
			vector<int> v(m + 5), u(m + 5);
			fo(j, 1, m){
				{
					int l = 0, r = i + 1;
					while(r - l > 1){
						int mid = l + r >> 1;
						if(sumC(j, mid, i) == 0) r = mid;
						else l = mid;
					}
					v[j] = i - r + 1;
				}
				{
					int l = 0, r = i + 1;
					while(r - l > 1){
						int mid = l + r >> 1;
						if(sumC(j, mid, i) <= 1) r = mid;
						else l = mid;
					}
					u[j] = i - r + 1;
				}
			}
			vector<int> L(m + 5), R(m + 5);
			{
				stack<int> st;
				fo(j, 1, m){
					while(len(st) and v[st.top()] >= u[j]) st.pop();
					L[j] = (len(st) ? st.top() : 0);
					st.push(j);
				}
			}
			{
				stack<int> st;
				fd(j, m, 1){
					while(len(st) and v[st.top()] >= u[j]) st.pop();
					R[j] = (len(st) ? st.top() : m + 1);
					st.push(j);
				}
			}
			fo(j, 1, m) if(u[j] > 0 and sumC(j, i - u[j] + 1, i) == k){
				int lo = L[j] + 1;
				int hi = R[j] - 1;
				maxi(res, u[j] * (hi - lo + 1));
			}
		}
		cout << res;
	}
}

namespace sub5{
	bool check(){
		return 1;
	}
	void solve(){
		
	}
}

inline void solve(){
	cin >> n >> m >> k;
	fo(i, 1, n) fo(j, 1, m){
		cin >> a[i][j];
		s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + a[i][j] - '0';
	}
	fo(i, 1, n){
		fo(j, 1, m) row[i][j] = row[i][j - 1] + a[i][j] - '0';
	}
	fo(j, 1, m){
		fo(i, 1, n) col[j][i] = col[j][i - 1] + a[i][j] - '0';
	}
	if(sub1::check()) sub1::solve();
	else if(sub2::check()) sub2::solve();
	else if(sub3::check()) sub3::solve();
	else if(sub4::check()) sub4::solve();
	else sub5::solve();
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; ///cin >> o;
	while(o --> 0) solve();
}
