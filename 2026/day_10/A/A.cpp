#include <bits/stdc++.h>

#define PI 3.14159265358979323846
#define EPS 1e-6
#define INF 1000000000

#define _ ios_base::sync_with_stdio(0), cin.tie(0), cout.tie(0), cout.precision(15);
#define FOR(i, a, b) for(int i=int(a); i<int(b); i++)
#define RFOR(i, a, b) for(int i=int(a)-1; i>=int(b); i--)
#define FORC(cont, it) for(decltype((cont).begin()) it = (cont).begin(); it != (cont).end(); it++)
#define RFORC(cont, it) for(decltype((cont).rbegin()) it = (cont).rbegin(); it != (cont).rend(); it++)
#define pb push_back

using namespace std;

typedef long long ll;
typedef pair<int, int> ii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;

#define MAXN 1000
#define MOD 1000000007

int n, m, src, dest;
int dist[MAXN], q[MAXN], work[MAXN];

struct Edge {
    int to, rev;
    int f = 0, cap;

    Edge() {}
    Edge(int t, int r, int c) :
        to(t), rev(r), cap(c) {}
};
vector<Edge> graph[MAXN];

void addEdge(int s, int t, int cap) {
    graph[s].pb(Edge(t, graph[t].size(), cap));
    graph[t].pb(Edge(s, graph[s].size() - 1, 0));
}

bool dinitz_bfs() {
    memset(dist, -1, sizeof(dist));
    dist[src] = 0;
    int qt = 0;
    q[qt++] = src;
    FOR(qh, 0, qt) {
        int u = q[qh];
        FOR(j, 0, graph[u].size()) {
            Edge &e = graph[u][j];
            int v = e.to;
            if (dist[v] < 0 && e.f < e.cap) {
                dist[v] = dist[u] + 1;
                q[qt++] = v;
            }
        }
    }
    return dist[dest] >= 0;
}

int dinitz_dfs(int u, int f) {
    if (u == dest)  return f;

    for (int &i = work[u]; i < (int) graph[u].size(); i++) {
        Edge &e = graph[u][i];
        if (e.cap <= e.f)   continue;
        int v = e.to;
        if (dist[v] == dist[u] + 1) {
            int df = dinitz_dfs(v, min(f, e.cap - e.f));
            if (df > 0) {
                e.f += df;
                graph[v][e.rev].f -= df;
                return df;
            }
        }
    }
    return 0;
}

int maxFlow() {
    int result = 0;
    while (dinitz_bfs()) {
        memset(work, 0, sizeof(work));
        while (int delta = dinitz_dfs(src, INT_MAX))
            result += delta;
    }
    return result;
}

map<int, vector<string>> matrix; 

void clean() {
    FOR(i, 0, MAXN) {
        graph[i].clear();
    }
    src = 0;
    dest = 300;
    memset(dist, 0, sizeof(dist));
    memset(q, 0, sizeof(q));
    memset(work, 0, sizeof(work));
}

int getKey(ii p) {
    return p.first * 10000 + p.second;
}

vector<ii> MOVES = {
    {0, 1},
    {0, -1},
    {1, 0},
    {-1, 0}
};

void findExits(const vector<string>& mat, unordered_map<int, int>& exits, ii p, int r) {
    queue<ii> q;
    unordered_set<int> v;

    q.push(p);
    v.insert(getKey(p));

    int cost = -1;
    while (q.size()) {
        int ssize = q.size();
        cost ++;
        while (ssize --) {
            p = q.front();
            q.pop();

            if (mat[p.first][p.second] == 'S') {
                int e = exits[getKey(p)];
                graph[r].pb(Edge(e, graph[e].size(), 10000-cost));
                graph[e].pb(Edge(r, graph[r].size(), 10000-cost));
            }

            for (ii move : MOVES) {
                ii next = ii(p.first + move.first, p.second + move.second);
                if (v.find(getKey(next)) != v.end()) {
                    continue;
                }

                if (mat[next.first][next.second] == '#') {
                    continue;
                }
                
                q.push(next);
                v.insert(getKey(next));
            } 
        }
    }
}

int runMat(const vector<string>& mat) {
    unordered_map<int, int> exits;
    int e = 100;
    FOR (i, 0, mat.size()) {
        FOR (j, 0, mat[i].size()) {
            if (mat[i][j] == 'S') {
                exits[getKey(ii(i, j))] = e;
                graph[e].pb(Edge(dest, graph[dest].size(), 10000000));
                graph[dest].pb(Edge(e, graph[e].size(), 10000000));
                e ++;
            }
        }
    }

    int r = 0;
    FOR (i, 0, mat.size()) {
        FOR (j, 0, mat[i].size()) {
            if (mat[i][j] == '@') {
                graph[src].pb(Edge(r, graph[r].size(), 10000000));
                graph[r].pb(Edge(src, graph[src].size(), 10000000));
                findExits(mat, exits, ii(i, j), r ++);
            }
        }
    }

    return r;
}

ll solve() {
    ll ans = 1;
    for (auto& [key, mat] : matrix) {
        clean();

        ll r = runMat(mat);

        ll pre = maxFlow();        
        ans = ans * llabs(pre - r * 10000LL);
    }

    return ans;
}


void read() {
    int i = 0;
    string line;
    while (getline(cin, line)) {
        if (line == "") {
            i ++;
            continue;
        }

        matrix[i].pb(line);
    }
}

int main() { _
    read();

    cout << solve() << endl;

    return 0;
}
