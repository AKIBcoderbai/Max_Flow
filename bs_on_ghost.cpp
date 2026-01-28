#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define INF 1e15
#define pb push_back
// ... [Include your Dinic Class Here] ...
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


struct Point { int r, c; };
int dists[55][55]; // dists[ghost_id][human_id]
vector<Point> ghosts, humans;
int n_grid;
char grid[30][30];

// BFS to fill distances from a specific starting point
void bfs(Point start, int ghost_idx) {
    int d[30][30];
    memset(d, -1, sizeof(d));
    
    queue<Point> q;
    q.push(start);
    d[start.r][start.c] = 0;
    
    int dr[] = {0, 0, 1, -1};
    int dc[] = {1, -1, 0, 0};
    
    while(!q.empty()) {
        Point u = q.front(); q.pop();
        
        // If this cell is a human, record the distance
        // (Optimization: Map (r,c) to human_idx to avoid linear search)
        for(int i=0; i<humans.size(); i++) {
            if(humans[i].r == u.r && humans[i].c == u.c) {
                dists[ghost_idx][i] = d[u.r][u.c];
            }
        }
        
        for(int i=0; i<4; i++) {
            int nr = u.r + dr[i];
            int nc = u.c + dc[i];
            if(nr >= 0 && nr < n_grid && nc >= 0 && nc < n_grid && 
               grid[nr][nc] != '#' && d[nr][nc] == -1) {
                d[nr][nc] = d[u.r][u.c] + 1;
                q.push({nr, nc});
            }
        }
    }
}

bool check(int time_limit) {
    int G = ghosts.size();
    int H = humans.size();
    int S = G + H;
    int T = G + H + 1;
    
    FordFulkerson graph(T + 1);
    
    // Source -> Ghosts
    for(int i=0; i<G; i++) graph.add_edge(S, i, 1);
    
    // Humans -> Sink
    for(int i=0; i<H; i++) graph.add_edge(G + i, T, 1);
    
    // Ghost -> Human (if reachable within limit)
    for(int i=0; i<G; i++) {
        for(int j=0; j<H; j++) {
            if(dists[i][j] != -1) {
                int cost = 2 * dists[i][j] + 2;
                if(cost <= time_limit) {
                    graph.add_edge(i, G + j, 1);
                }
            }
        }
    }
    
    return graph.run_max_flow(S, T) == H;
}

void solve(int t_case) {
    cin >> n_grid;
    ghosts.clear();
    humans.clear();
    
    for(int i=0; i<n_grid; i++) {
        for(int j=0; j<n_grid; j++) {
            cin >> grid[i][j];
            if(grid[i][j] == 'G') ghosts.push_back({i, j});
            if(grid[i][j] == 'H') humans.push_back({i, j});
        }
    }
    
    // Initialize distances
    memset(dists, -1, sizeof(dists));
    for(int i=0; i<ghosts.size(); i++) {
        bfs(ghosts[i], i);
    }
    
    // Binary Search on Answer
    int low = 0, high = 100000, ans = -1;
    
    while(low <= high) {
        int mid = low + (high - low) / 2;
        if(check(mid)) {
            ans = mid;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    
    cout << "Case " << t_case << ": ";
    if(ans == -1) cout << "Vuter Dol Kupokat" << endl;
    else cout << ans << endl;
}

int main() {
    int t;
    cin >> t;
    for(int i=1; i<=t; i++) solve(i);
    return 0;
}