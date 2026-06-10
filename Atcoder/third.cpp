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

// ===================== MAIN =====================
void solve(){
    
    /*
        i th gem -> c[i] color 
        i th gem -> v[i] value 
        
        choose k gems from these n gems such that it has m distinct colors  and maximum possible 
        value, 
        so we've to maximize the value of chosen m different colored gems

        Step 1: Store the value of colors, if two gems have same color then chose the one with 
        maximum value

        C:  1  1  1  2  3 
        V: 30 40 50 10 20
        
        n k m 
        5 3 2

        (50, 1), (40, 1), (30, 1), (20, 3), (10, 2) 

        atleast m different color, 
        i.e. atleast 2 different color 

        (50, 1) , (20, 3) => m = 2; => sum = 70
        now one left to choose (40, 1) => 70 + 40 = 110 
    
    */
    vector<vector<int>> vec;

    int m, k, n; cin >> n >> k >> m;
    vi c(n), v(n);

    rep(i, 0, n) {
        cin >> c[i] >> v[i];
        vec.push_back({v[i], c[i], 0});
    }
    
    sort(rall(vec));
    rep(i, 0, n){
        // cout << vec[i][0] << " ";
    }
    int value = 0;
    vector<int> vis(10001, 0);

    for(int i=0; i<n&&m>0; ++i){
        if(!vis[vec[i][1]]){      // color not used yet
            vis[vec[i][1]] = 1;
            // while(i+1<n){
            //     if(vec[i][1] == vec[i+1][1]) i++;
            //     else break;
            // }
            value += vec[i][0];
            m--;
            k--;
        }else{
            continue;
        }
    }

    // now m distinct colors used, now just use the sorted property
    // and add to values

    for(int i=0; i<n && k>0; ++i){
        if(vis[vec[i][1]] == 0){
            cout << "YES" ;
            value += vec[i][0]; 
            k--;
        }
    }
    cout << value << endl;
}

int main(){
    fastio();

    #ifndef ONLINE_JUDGE
        freopen("Error.txt", "w", stderr);
    #endif

    solve();

    return 0;
}