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
#define sz 456
#define ii pair<int, int>
#define fi first
#define se second

int n, a[mxn], first[mxn], last[mxn], p[mxn];
int maxx[20][mxn], minn[20][mxn], bit[mxn];

void upd(int i, int x){
	while(i <= n){
		bit[i] += x;
		i += i & -i;
	}
}

int get(int i){
	int r = 0;
	while(i >= 1){
		r += bit[i];
		i -= i & -i;
	}
	return r;
}

inline void solve(){
	cin >> n;
	fo(i, 1, n) cin >> a[i];
	fo(i, 1, n){
		if(first[a[i]] == 0) first[a[i]] = i;
		last[a[i]] = i;
	}
	fo(i, 1, n){
		maxx[0][i] = last[a[i]];
		minn[0][i] = first[a[i]];
	}
	for(int k = 1; (1<<k) <= n; ++k){
		for(int i = 1; i + (1<<k) - 1 <= n; ++i){
			maxx[k][i] = max(maxx[k - 1][i], maxx[k - 1][i + (1<<(k-1))]);
			minn[k][i] = min(minn[k - 1][i], minn[k - 1][i + (1<<(k-1))]);
		}
	}
	auto Max = [&](int l, int r){
		int k = 63 - __builtin_clzll(r - l + 1);
		return max(maxx[k][l], maxx[k][r - (1<<k) + 1]);
	};
	auto Min = [&](int l, int r){
		int k = 63 - __builtin_clzll(r - l + 1);
		return min(minn[k][l], minn[k][r - (1<<k) + 1]);
	};
	fo(i, 1, n){
		int l = i - 1, r = n + 1;
		while(r - l > 1){
			int mid = l + r >> 1;
			if(Min(i, mid) >= i) l = mid;
			else r = mid;
		}
		if(l >= i) p[i] = l;
	}
	vector<ii> q;
	fo(i, 1, n){
		int l = 0, r = i + 1;
		while(r - l > 1){
			int mid = l + r >> 1;
			if(Max(mid, i) > i) l = mid;
			else r = mid;
		}
		if(r <= i) q.push_back({r, i});
	}
	sort(all(q), [](ii &x, ii &y){
		if(x.fi / sz == y.fi / sz){
			if((x.fi / sz) & 1) return x.se > y.se;
			return x.se < y.se;
		}
		return x.fi < y.fi;
	});
	auto add = [&](int x){
		if(x == 0) return;
		upd(x, +1);
	};
	auto del = [&](int x){
		if(x == 0) return;
		upd(x, -1);
	};
	int res = 0, L = 1, R = 0;
	for(auto &[l, r] : q){
		while(L > l) add(p[--L]);
		while(R < r) add(p[++R]);
		while(L < l) del(p[L++]);
		while(R > r) del(p[R--]);
		res += get(n) - get(r - 1);
	}
	cout << res;
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; ///cin >> o;
	while(o --> 0) solve();
}
