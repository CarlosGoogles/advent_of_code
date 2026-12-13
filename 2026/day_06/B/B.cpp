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

#define MAXN    10000
#define MAXK    1000000009
#define MOD     1000000007

int N = 0;

struct Node {
    int id;
    int x;
    int y;
};

unordered_set<int> graph[MAXN];
int mat[50][50];
unordered_map<int,ii> inits = {
    {1, {47, 30}},
    {2, {29, 59}},
    {3, {56, 35}}
};
unordered_map<int, ii> acts;

void updateActs() {
    acts.clear();
    FOR(i, 0, 41) {
        FOR(j, 0, 41) {
            acts[mat[i][j]] = ii(i, j);
        }
    }
}

ii check() {
    int dx = inits[1].first - acts[1].first;
    int dy = inits[1].second - acts[1].second;

    if (acts[2].first + dx != inits[2].first || acts[2].second + dy != inits[2].second) {
        return ii(-1, -1);
    }

    if (acts[3].first + dx != inits[3].first || acts[3].second + dy != inits[3].second) {
        return ii(-1, -1);
    }

    return acts[2026];
}

void rotate() {
    FOR (i, 0, 41) {
        FOR (j, i, 41) {
            int temp = mat[i][j];

            mat[i][j] = mat[j][41 - i];
            mat[j][41 - i] = mat[41 - i][41 - j];
            mat[41 - i][41 - j] = mat[41 - j][i];
            mat[41 - j][i] = temp;
        }
    }
}

void flip() {
    FOR (i, 0, 41) {
        FOR (j, i, 41) {
            swap(mat[i][j], mat[j][i]);
        }
    }
}

ii validate() {
    FOR (i, 0, 2) {
        FOR(j, 0, 4) {
            updateActs();
            ii ans = check();
            if (ans.first != -1) {
                return ans;
            }

            rotate();
        }

        flip();
    }

    return ii(-1, -1);
}

vector<string> split(string str, char delimiter) {
    vector<string> internal;
    stringstream ss(str);
    string tok;

    while (getline(ss, tok, delimiter)) {
        internal.pb(tok);
    }

    return internal;
}

int buildMatrix(int num) {
    queue<Node> q;
    q.push(Node{num, 0, 0});
    mat[0][0] = num;

    while (!q.empty()) {
        Node node = q.front();
        q.pop();
        
        priority_queue<ii> pq;
        for (int next : graph[node.id]) {
            pq.push(ii(graph[next].size(), next));
        }

        pq.push(ii(graph[node.id].size(), node.id));
        while (pq.size()) {
            ii t = pq.top();
            pq.pop();
            int next = t.second;

            if (node.x < 40 && mat[node.x + 1][node.y] == -1) {
                mat[node.x + 1][node.y] = next;
                q.push(Node{next, node.x + 1, node.y});
            }
            else {
                mat[node.x][node.y + 1] = next;
                q.push(Node{next, node.x, node.y + 1});
            }

            graph[node.id].erase(next);
            graph[next].erase(node.id);
        }
    }

    return -1;
}


string solve(vector<string> instructions) {
    FOR (i, 0, MAXN) {
        graph[i].clear();
    }
    memset(mat, -1, sizeof(mat));

    for (string line : instructions) {
        vector<string> parts = split(line, '-');
        int a = atoi(parts[0].c_str());

        vector<string> parts2 = split(parts[1], ',');
        FOR (i, 0, parts2.size()) {
            int b = atoi(parts2[i].c_str());
            graph[a].insert(b);
            graph[b].insert(a);
        }
    }

    int num = -1;
    for (int i = 1; i <= 2026; i++) {
        if (graph[i].size() == 2) {
            num = i;
            break;
        }
    }

    buildMatrix(num);

    ii res = validate();
    string ans = to_string(res.first) + "," + to_string(res.second);
    return ans;
}

int main() { _
    freopen("in", "r", stdin);
    freopen("out", "w", stdout);

    string line;
    vector<string> instructions;
    while (getline(cin, line)) {
        instructions.pb(line);
    }

    cout << solve(instructions) << endl;

    return 0;
}
