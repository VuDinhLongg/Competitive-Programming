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
#define ii pair<int, int>
#define fi first
#define se second

struct edge{
	int u, v, w;
};

int n, m, p, x[mxn], id[mxn];
int dsu[mxn], sz[mxn];
int in[mxn], out[mxn], now;
vector<ii> g[mxn];
vector<edge> edges;

void reset(){
	fo(u, 1, n){
		id[u] = 0;
		g[u].clear();
	}
	edges.clear();
}

int find(int u){
	return u == dsu[u] ? u : dsu[u] = find(dsu[u]);
}

bool merge(int u, int v){
	u = find(u); v = find(v);
	if(u == v) return 0;
	dsu[v] = u;
	return 1;
}

void build(){
	fo(u, 1, n) dsu[u] = u;
	for(auto &[u, v, w] : edges) if(merge(u, v)){
		// cout << u << ' ' << v << ' ' << w, el;
		g[u].push_back({v, w});
		g[v].push_back({u, w});
	}
}

// fuck

int u1, v1, w1;

void dfs1(int u, int par){
	in[u] = ++now;
	sz[u] = 0;
	if(id[u]) ++sz[u];
	for(auto &[v, w] : g[u]) if(v != par){
		dfs1(v, u);
		sz[u] += sz[v];
		if(0 < sz[v] and sz[v] < p and maxi(w1, w)){
			u1 = u;
			v1 = v;
		}
	}
	out[u] = now;
}

void MaxMin(){
	now = 0;
	w1 = -1e9;
	dfs1(1, 0);
	// cout << u1 << ' ' << v1, el;
	vector<int> ans1, ans2;
	int min1 = n, min2 = n;
	fo(i, 1, p){
		if(in[v1] <= in[x[i]] and in[x[i]] <= out[v1]){
			ans1.push_back(x[i]);
			mini(min1, i);
		}else{
			ans2.push_back(x[i]);
			mini(min2, i);
		}
	}
	vector<int> ans(n + 1);
	for(int &u : ans1) ans[id[u]] = min2;
	for(int &u : ans2) ans[id[u]] = min1;
	fo(i, 1, p) cout << ans[i] << ' '; el;
}

// fuck

void MinMax(){
	vector<edge> tmp;
	fo(u, 1, n) for(auto &[v, w] : g[u]) if(u < v) tmp.push_back({u, v, w});
	sort(all(tmp), [](edge &e1, edge &e2){
		return e1.w < e2.w;
	});
	vector<int> cnt(n + 1, 0), ans(n + 1);
	fo(u, 1, n){
		dsu[u] = u;
		if(id[u]) cnt[u] = 1;
	}
	for(auto &[u, v, w] : tmp){
		u = find(u); v = find(v);
		if(cnt[u] == 1 and id[v]) ans[id[u]] = id[v];
		if(cnt[v] == 1 and id[u]) ans[id[v]] = id[u];
		if(id[u] < id[v]) swap(u, v);
		dsu[v] = u;
		cnt[u] += cnt[v];
	}
	fo(i, 1, p) cout << ans[i] << ' '; el;
}

inline void solve(){
	cin >> n >> m >> p;
	fo(i, 1, p) cin >> x[i], id[x[i]] = i;
	fo(i, 1, m){
		int u, v, w; cin >> u >> v >> w;
		edges.push_back({u, v, w});
	}
	sort(all(edges), [](edge &e1, edge &e2){
		return e1.w < e2.w;
	});
	build();
	MaxMin();
	MinMax();
	reset();
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; cin >> o;
	while(o --> 0) solve();
}
