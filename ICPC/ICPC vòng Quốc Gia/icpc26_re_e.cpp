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
#define ii array<int, 2>
#define iii array<int, 3>

int n, k, a, b, s[mxn];
int cnt[mxn], s_vn[mxn], s_fr[mxn], s_dn[mxn], s_vno[mxn];

inline void solve(){
	cin >> n >> k >> a >> b;
	fo(i, 1, n) cin >> s[i];
	// VN
	vector<iii> vn;
	fo(i, 1, b) vn.push_back({s[i], (i <= a ? 1 : 0), i});
	sort(all(vn), [](iii &x, iii &y){
		if(x[0] == y[0]) return x[1] > y[1];
		return x[0] > y[0];
	});
	fo(i, 1, len(vn)){
		cnt[i] = cnt[i - 1] + vn[i - 1][1];
		s_vn[i] = s_vn[i - 1] + vn[i - 1][0];
	}
	// FR
	vector<ii> fr;
	fo(i, b + 1, n) fr.push_back({s[i], i});
	sort(all(fr), [](ii &x, ii &y){
		return x[0] > y[0];
	});
	fo(i, 1, len(fr)){
		s_fr[i] = s_fr[i - 1] + fr[i - 1][0];
	}
	// DN
	vector<ii> dn;
	fo(i, 1, a) dn.push_back({s[i], i});
	sort(all(dn), [](ii &x, ii &y){
		return x[0] > y[0];
	});
	fo(i, 1, len(dn)){
		s_dn[i] = s_dn[i - 1] + dn[i - 1][0];
	}
	// VN others
	vector<ii> vno;
	fo(i, a + 1, b) vno.push_back({s[i], i});
	sort(all(vno), [](ii &x, ii &y){
		return x[0] > y[0];
	});
	fo(i, 1, len(vno)){
		s_vno[i] = s_vno[i - 1] + vno[i - 1][0];
	}
	int res = -1, n_vn = 0, n_fr = 0, n_dn = 0, n_vno = 0;
	fo(i, k / 2 + 1, k) if(i <= len(vn) and k - i <= len(fr) and len(dn) > i / 2){ // lay i VN, k - i FR
		if(cnt[i] > i / 2){ // TH1 : co du > i / 2 nguoi DN trong i nguoi VN dau tien
			int ans = s_vn[i] + s_fr[k - i];
			if(maxi(res, ans)){
				n_vn = i;
				n_fr = k - i;
				n_dn = 0;
				n_vno = 0;
			}
		}else{ // TH2 : ko du > i / 2 nguoi DN trong i nguoi VN dau tien
			int ans = s_dn[i / 2 + 1] + s_vno[i - (i / 2 + 1)] + s_fr[k - i];
			if(maxi(res, ans)){
				n_vn = 0;
				n_fr = k - i;
				n_dn = i / 2 + 1;
				n_vno = i - (i / 2 + 1);
			}
		}
	}
	cout << res, el;
	if(res > -1){
		rep(i, n_vn) cout << vn[i][2] << ' ';
		rep(i, n_fr) cout << fr[i][1] << ' ';
		rep(i, n_dn) cout << dn[i][1] << ' ';
		rep(i, n_vno) cout << vno[i][1] << ' ';
		el;
	}
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; cin >> o;
	while(o --> 0) solve();
}
