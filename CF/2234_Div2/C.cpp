#include <bits/stdc++.h>
using namespace std;

// ===================== FAST IO =====================
#define fastio() ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

// ===================== TYPEDEFS =====================
using ll  = long long;
using ull = unsigned long long;
using ld  = long double;

using pii = pair<int,int>;
using pll = pair<ll,ll>;

using vi  = vector<int>;
using vll = vector<ll>;
using vpi = vector<pii>;
using vpl = vector<pll>;

// ===================== MACROS =====================
#define pb push_back
#define ff first
#define ss second
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

#define sz(x) (int)(x).size()

#define endl '\n'

// ===================== LOOPS =====================
#define rep(i,a,b) for(int i = (a); i < (b); ++i)
#define rrep(i,a,b) for(int i = (a); i >= (b); --i)

#define each(x,a) for(auto &x : a)

// ===================== CONSTANTS =====================
const int INF = 1e9;
const ll LINF = 1e18;
const int MOD = 1e9 + 7;
const int MOD2 = 998244353;

// ===================== DEBUG =====================
#ifndef ONLINE_JUDGE
    #define debug(x) cerr << #x << " = "; _print(x); cerr << endl;
#else
    #define debug(x)
#endif

void _print(int x){ cerr << x; }
void _print(ll x){ cerr << x; }
void _print(char x){ cerr << x; }
void _print(string x){ cerr << x; }
void _print(bool x){ cerr << x; }

template<class T,class V> void _print(pair<T,V> p);
template<class T> void _print(vector<T> v);
template<class T> void _print(set<T> v);
template<class T,class V> void _print(map<T,V> v);

template<class T,class V>
void _print(pair<T,V> p){
    cerr << "{";
    _print(p.ff);
    cerr << ",";
    _print(p.ss);
    cerr << "}";
}

template<class T>
void _print(vector<T> v){
    cerr << "[ ";
    for(T i : v){
        _print(i);
        cerr << " ";
    }
    cerr << "]";
}

template<class T>
void _print(set<T> v){
    cerr << "[ ";
    for(T i : v){
        _print(i);
        cerr << " ";
    }
    cerr << "]";
}

template<class T,class V>
void _print(map<T,V> v){
    cerr << "[ ";
    for(auto i : v){
        _print(i);
        cerr << " ";
    }
    cerr << "]";
}

// ===================== MATH =====================
ll gcdll(ll a, ll b){
    return (b == 0 ? a : gcdll(b, a % b));
}

ll lcmll(ll a, ll b){
    return (a / gcdll(a,b)) * b;
}

ll modpow(ll a, ll b, ll mod = MOD){
    ll res = 1;
    while(b){
        if(b & 1) res = (res * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return res;
}

ll modinv(ll a, ll mod = MOD){
    return modpow(a, mod - 2, mod);
}

// ===================== PRIME =====================
bool isPrime(ll n){
    if(n < 2) return false;
    for(ll i = 2; i * i <= n; ++i){
        if(n % i == 0) return false;
    }
    return true;
}

// ===================== SIEVE =====================
vector<bool> sieve(int n){
    vector<bool> prime(n + 1, true);

    prime[0] = prime[1] = false;

    for(int i = 2; i * i <= n; ++i){
        if(prime[i]){
            for(int j = i * i; j <= n; j += i){
                prime[j] = false;
            }
        }
    }

    return prime;
}

// ===================== DIRECTIONS =====================
int dx[4] = {-1, 0, 1, 0};
int dy[4] = {0, 1, 0, -1};

int dx8[8] = {-1,-1,0,1,1,1,0,-1};
int dy8[8] = {0,1,1,1,0,-1,-1,-1};

// ===================== CUSTOM SORT =====================
bool cmp(const pii &a, const pii &b){
    if(a.ff == b.ff) return a.ss < b.ss;
    return a.ff < b.ff;
}


// ===================== MAIN =====================    int n; cin >> n;
   struct DSU {
    vector<int> p, sz;

    DSU(int n) {
        p.resize(n);
        sz.assign(n, 1);
        iota(all(p), 0);
    }

    int find(int x) {
        return p[x] == x ? x : p[x] = find(p[x]);
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b]) swap(a, b);

        p[b] = a;
        sz[a] += sz[b];
    }

    int size(int x) {
        return sz[find(x)];
    }
};

void solve() {
    int n;
    cin >> n;

    vector<ll> h(n);
    rep(i, 0, n) cin >> h[i];

    vector<ll> answer(n);

    for (int k = 0; k < n; k++) {

        int m = n - 1;

        ll leftWall  = h[k];
        ll rightWall = h[(k - 1 + n) % n];

        DSU dsu(m);

        unordered_map<ll, vector<int>> events;
        vector<ll> times;

        times.pb(leftWall + 1);
        times.pb(rightWall + 1);

        for (int j = 0; j < m - 1; j++) {
            ll cur = h[(k + j + 1) % n];

            events[cur + 1].pb(j);
            times.pb(cur + 1);
        }

        sort(all(times));
        times.erase(unique(all(times)), times.end());

        bool leftForced = false;
        bool rightForced = false;

        auto activeCount = [&]() -> ll {

            ll inactive = 0;

            if (leftForced && rightForced) {

                int a = dsu.find(0);
                int b = dsu.find(m - 1);

                if (a == b)
                    inactive = dsu.sz[a];
                else
                    inactive = 1LL * dsu.sz[a] + dsu.sz[b];
            }
            else if (leftForced) {
                inactive = dsu.size(0);
            }
            else if (rightForced) {
                inactive = dsu.size(m - 1);
            }

            return 1LL * m - inactive;
        };

        ll curHeight = 1;
        ll ans = 0;

        for (ll t : times) {

            ans += activeCount() * (t - curHeight);

            if (t == leftWall + 1) leftForced = true;
            if (t == rightWall + 1) rightForced = true;

            auto it = events.find(t);

            if (it != events.end()) {
                for (int edge : it->second) {
                    dsu.unite(edge, edge + 1);
                }
            }

            curHeight = t;
        }

        answer[k] = ans;
    }

    for (int i = 0; i < n; i++) {
        cout << answer[i] << " \n"[i == n - 1];
    }
}

int main(){
    fastio();

    #ifndef ONLINE_JUDGE
        freopen("Error.txt", "w", stderr);
    #endif

    int t = 1;
    cin >> t;

    while(t--){
        solve();
    }

    return 0;
}
