const template = `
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


// ===================== LOOPS =====================
#define rep(i,a,b) for(int i = (a); i < (b); ++i)
#define rrep(i,a,b) for(int i = (a); i >= (b); --i)

#define each(x,a) for(auto &x : a)

// ===================== CONSTANTS =====================
const int INF = 1e9;
const ll LINF = 1e18;
const int MOD = 1e9 + 7;
const int MOD2 = 998244353;
`;

document.getElementById("copyBtn").addEventListener("click", async () => {
    await navigator.clipboard.writeText(template);
});