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

class Edge {
public:
    int u, v;
    ll capacity;
    ll flow;
    Edge* residualEdge;

    Edge(int _u, int _v, long long _cap) {
        u = _u;
        v = _v;
        capacity = _cap;
        flow = 0;
        residualEdge = nullptr;
    }

    ll get_remaining_capacity() {
        return capacity - flow;
    }

    void augment(ll bottleNeck) {
        flow += bottleNeck;
        residualEdge->flow -= bottleNeck;
    }
    // ---------------------------------------------------------
    // STL COMPATIBILITY SECTION
    // ---------------------------------------------------------
    bool operator<(const Edge& other) const {
        if (u != other.u) return u < other.u;
        if (v != other.v) return v < other.v;
        return capacity < other.capacity; // Tie-breaker (optional)
    }

    // 3. Equality Operator for comparisons and unique()
    bool operator==(const Edge& other) const {
        return u == other.u && v == other.v && capacity == other.capacity;
    }
    friend ostream& operator<<(ostream& os, const Edge& e) {
        return os << e.u << " " << e.v << " " << e.flow << "/" << e.capacity;
    }
};

struct EdgeHash {
    size_t operator()(const Edge& e) const {
        // Simple hash combining u and v
        return hash<int>()(e.u) ^ (hash<int>()(e.v) << 1);
    }
};

class FordFulkerson {
    int n;
    vector<vector<Edge*>> adj;
    vector<Edge*> edges;

public:
    FordFulkerson(int _n) {
        n = _n;
        adj.resize(n+1);
    }

    void add_edge(int u, int v, ll cap) {

        Edge* forward = new Edge(u, v, cap);
        Edge* backward = new Edge(v, u, 0);

        forward->residualEdge = backward;
        backward->residualEdge = forward;

        adj[u].push_back(forward);
        adj[v].push_back(backward);

        edges.push_back(forward);
    }

    bool bfs(int s, int t, vector<Edge*> &parent) {
        fill(parent.begin(), parent.end(), nullptr);
        vector<bool> visited(n+1, false);

        queue<int> q;
        q.push(s);
        visited[s] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (Edge* e : adj[u]) {
                int v=e->v;
                if (!visited[v] && e->get_remaining_capacity() > 0) {
                    visited[v] = true;
                    parent[v] = e;
                   q.push(v);
                    if (v == t) return true;
                } 
            }
        }
        return false;
    }

    void bfs2(int s,int t,vector<Edge>& cut_edges)
    {
        vector<bool> visited(n+1, false);

        queue<int> q;
        q.push(s);
        visited[s] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (Edge* e : adj[u]) {
                int v=e->v;
                if (!visited[v] && e->get_remaining_capacity()>0) {
                    visited[v] = true;
                    q.push(v); 
                }
            }
        }
        set<int> vis_set;
        for(int i=1;i<=n;i++) 
        {
            if(visited[i]) vis_set.insert(i);
        }
        for(int i=1;i<=n;i++)
        {
            if(visited[i])
            {
                for(auto e:adj[i])
                {
                    if(vis_set.count(e->v)==0)
                    cut_edges.pb(*e);
                }
            }
        }
    }

    
    ll run_max_flow(int s, int t) {
        ll max_flow = 0;
        vector<Edge*> parent(n+1);

        while (bfs(s, t, parent)) {
            ll path_flow = INF; 

            int curr = t;
            while (curr != s) {
                Edge* edge = parent[curr];
                path_flow = min(path_flow, edge->get_remaining_capacity());
                curr = edge->u;
            }

            curr = t;
            while (curr != s) {
                Edge* edge = parent[curr];
                edge->augment(path_flow);
                curr = edge->u;
            }

            max_flow += path_flow;
        }

        return max_flow;
    }

    void print_results(ll max_flow) {
        cout << max_flow << endl;

        for (Edge* e : edges) {
            cout << e->u << " " << e->v << " " << e->flow << "/" << e->capacity << endl;
        }
    }
    vector<Edge*> get_all_edges(){
        return edges;
    }
};


void solve() {
    // your code here
    int n,m;
    cin>>n>>m;

    FordFulkerson graph(n+1);

    vector<vector<int>> adj(n+1);

    for (int i = 0; i < m; i++) {
        int u, v;
        long long c;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }

    int c=adj[1].size()+1;
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<adj[i].size();j++)
        {
            graph.add_edge(i,adj[i][j],c);
        }
    }
    int s, t;
    s=1;
    t=n;
    ll max_flow = graph.run_max_flow(s, t);
    vector<Edge>cut_edges;
    graph.bfs2(1,n,cut_edges);
    set<pii> final_res;
    for(auto e:cut_edges)
    {
        final_res.insert({e.u,e.v});
    }
    cout<<final_res.size()<<nline;
    for(auto e:final_res)
    {
        cout<<e.ff<<" "<<e.ss<<nline;
    }
    //graph.print_results(max_flow);
}

int main() {
#ifndef ONLINE_JUDGE
freopen("Error.txt", "w", stderr);
#endif
    fastio();
    int t = 1;
    //cin >> t;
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

