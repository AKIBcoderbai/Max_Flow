/******************************
*    AkiB's CP Boilerplate    *
*******************************/
#include <bits/stdc++.h>
using namespace std;

struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

#define For(i,a,b) for(int i=(a); i<(b); ++i)
#define fastio() ios_base::sync_with_stdio(false);cin.tie(NULL);cout.tie(NULL)
#define MOD 1000000007
#define MOD1 998244353
#define INF 1e18
#define nline '\n'
#define pb push_back
#define ppb pop_back
#define makep make_pair
#define YES cout<<"Yes"<<nline;
#define NO cout<<"No"<<nline;
#define sortv sort(v.begin(),v.end());
#define sorta sort(a,a+n);

#define ff first
#define ss second
#define PI 3.141592653589793238462
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define set_bits __builtin_popcountll
#define f(i,n) for(ll i=0;i<n;i++)
#define Nk ll n,k;cin >> n >> k;
#define N ll n;cin >> n;
#define A ll a[n];f(i,n) cin >> a[i];
typedef long long ll;
#define MAX_N 100005;
typedef unsigned long long ull;
typedef long double lld;
typedef vector<int> vi;
typedef vector<ll> vll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;

#ifndef ONLINE_JUDGE
    #define debug(x) cerr << #x <<" "; _print(x); cerr << endl;
#else
    #define debug(x)
#endif

void _print(ll t) {cerr << t;}
void _print(int t) {cerr << t;}
void _print(string t) {cerr << t;}
void _print(char t) {cerr << t;}
void _print(lld t) {cerr << t;}
void _print(double t) {cerr << t;}
void _print(ull t) {cerr << t;}
template<class T, class V> void _print(pair<T,V> p);
template<class T> void _print(vector<T> v);
template<class T> void _print(set<T> v);
template<class T> void _print(multiset<T> v);
template<class T, class V> void _print(map<T,V> v);
template<class T, class V> void _print(pair<T,V> p) {cerr << "{"; _print(p.ff); cerr << ","; _print(p.ss); cerr << "}";}
template<class T> void _print(vector<T> v) {cerr << "[ "; for(T i : v) {_print(i); cerr << " ";} cerr << "]";}
template<class T> void _print(set<T> v) {cerr << "[ "; for(T i : v) {_print(i); cerr << " ";} cerr << "]";}
template<class T> void _print(multiset<T> v) {cerr << "[ "; for(T i : v) {_print(i); cerr << " ";} cerr << "]";}
template<class T, class V> void _print(map<T,V> v) {cerr << "[ "; for(auto i : v) {_print(i); cerr << " ";} cerr << "]";}

template<class T, class Container, class Compare>
void _print(priority_queue<T, Container, Compare> v) {
    cerr << "[ ";
    while (!v.empty()) {
        _print(v.top());
        cerr << " ";
        v.pop();
    }
    cerr << "]";
}
void setkthbit(ll &n, int k){ n |= (1LL << k); }
void resetkthbit(ll &n, int k){ n &= ~(1LL << k); }
void setrangebit(ll &n, int s, int e){
    int bit = e - s + 1;
    ll mask = (~(-1LL << bit)) << s;
    n |= mask;
}
void resetrangebit(ll &n, int s, int e){
    int bit = e - s + 1;
    ll mask = (~(-1LL << bit)) << s;
    n &= ~mask;
}
void printbit(ll n){
    if(n == 0) {cout << 0; return;}
    if(n == 1) {cout << 1; return;}
    printbit(n/2);
    cout << n%2;
}

void solve() {
    // your code here
    int n,m;
    cin>>n>>m;
    priority_queue<int>a,b;
    for(int i=0;i<n;i++) 
    {
        int x;
        cin>>x;
        a.push(x);
    }
    for(int i=0;i<m;i++) 
    {
        int x;
        cin>>x;
        b.push(x);
    }

    while(!a.empty() && !b.empty())
    {
        int am=a.top();
        a.pop();
        int bm=b.top();
        b.pop();
        //alice
        if(am>=bm)
        {
            a.push(am);
        }
        else
        {
            bm-=am;
            b.push(bm);
            a.push(am);
        }
        //
        am=-1;
        bm=-1;
        if(!a.empty())
        {
            am=a.top();
            a.pop();
        }
        
        if(!b.empty()) {
            bm=b.top();
            b.pop();
        }
        if(bm>=am)
        {
            if(bm!=-1)
            {
                b.push(bm);
            }
        }
        else
        {
            if(bm!=-1) b.push(bm);
            if(am!=-1) a.push(am-bm);
        }
    }

    if(a.empty()) cout<<"Bob"<<nline;
    else cout<<"Alice"<<nline;
}

int main() {
#ifndef ONLINE_JUDGE
freopen("Error.txt", "w", stderr);
#endif
    fastio();
    int t = 1;
    cin >> t;
    while(t--) solve();
    return 0;
}

/*
   -- TIPS --
   Use debug(x) for debugging in local.
   Use custom_hash in unordered_map for anti-hack.
   Use pb, ppb, mp, all(x), sz(x), ff, ss, etc. macros.
   Uncomment t for multi-testcases.
*/