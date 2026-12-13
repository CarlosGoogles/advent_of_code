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

unordered_set<int> graph[MAXN];
unordered_set<int> nodes;

vector<string> split(string str, char delimiter) {
    vector<string> internal;
    stringstream ss(str);
    string tok;

    while (getline(ss, tok, delimiter)) {
        internal.pb(tok);
    }

    return internal;
}

int solve2(int n) {
    while (true) {
        unordered_set<int> to_remove;
        FOR (i, 1, n + 1) {
            if (graph[i].size() < 4) {
                to_remove.insert(i);
            }
        }

        for (int val : to_remove) {
            unordered_set<int> neighbors = graph[val];
            for (int b : neighbors) {
                graph[b].erase(val);
            }
            graph[val].clear();
            nodes.erase(val);
        }

        if (nodes.size() == 1) {
            return *nodes.begin();
        }
    }

    return -1;
}


int solve(vector<string> instructions) {
    FOR (i, 0, MAXN) {
        graph[i].clear();
    }

    int n = 0;
    for (string line : instructions) {
        vector<string> parts = split(line, '-');
        int a = atoi(parts[0].c_str());
        nodes.insert(a);
        n = max(n, a);

        vector<string> parts2 = split(parts[1], ',');
        FOR (i, 0, parts2.size()) {
            int b = atoi(parts2[i].c_str());
            graph[a].insert(b);
            graph[b].insert(a);
            
            n = max(n, b);
            nodes.insert(b);
        }
    }

    int ans =solve2(n);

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
