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
#define clz(n) __builtin_clzll(n)
#define ctz(n) __builtin_ctzll(n)
#define one(n) __builtin_popcountll(n)
#define mask(n) (1ll << (n))
#define bit(n, i) ((n) >> (i) & 1)

string type;
int n;
string s;
vector<int> pos;

bool check(string &s){
	bool ok = 1;
	rep(i, 10){
		int t = 0;
		rep(j, n) if(s[j] == '1' and bit(pos[j], i)){
			t ^= 1;
		}
		if(s[n + i] != ('0' + t)) ok = 0;
	}
	int t = 0;
	for(char &c : s) if(c == '1') t ^= 1;
	if(s.back() == '1') t ^= 1;
	if(s.back() != ('0' + t)) ok = 0;
	return ok;
}

inline void solve(){
	cin >> type >> n >> s;
	fo(i, 1, 5000) if(one(i) > 1) pos.push_back(i);
	if(type == "first"){
		rep(i, 10){
			int t = 0;
			rep(j, n) if(s[j] == '1' and bit(pos[j], i)){
				t ^= 1;
			}
			s.push_back('0' + t);
		}
		int t = 0;
		for(char &c : s) if(c == '1') t ^= 1;
		s.push_back('0' + t);
		cout << s;
	}else{
		if(check(s)){
			cout << 0, el;
			cout << s.substr(0, n);
		}else{
			for(char &c : s){
				c = '0' + '1' - c;
				if(check(s)){
					cout << 1, el;
					cout << s.substr(0, n);
					return;
				}
				c = '0' + '1' - c;
			}
			cout << 2;
		}
	}
}

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int o = 1; ///cin >> o;
	while(o --> 0) solve();
}
