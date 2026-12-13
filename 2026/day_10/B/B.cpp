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

int OFFSET = 1000 * 1000;

map<int, vector<string>> matrix; 

vector<ii> MOVES = {
    {0, 1},
    {0, -1},
    {1, 0},
    {-1, 0}
};

string getKey(vector<ii> v) {
    string s = "";
    for (int i = 0; i < v.size(); i ++) {
        s += to_string(i) + " " + to_string(v[i].first) + " " + to_string(v[i].second) + "-"; 
    }
    return s;
}

bool isSolve(vector<string>& mat, vector<ii>& top) {
    for (ii p : top) {
        if (mat[p.first][p.second] != 'S') {
            return false;
        }
    }
    return true;
}

vector<ii> findNext(vector<string>& mat, vector<ii> top, ii move) {
    vector<ii> ret;

    for (ii t : top) {
        ii next = ii(t.first + move.first, t.second + move.second);

        if (mat[next.first][next.second] == '#') {
            ret.pb(t);
        }
        else {
            ret.pb(next);
        }
    }

    return ret;
}

int runMat(vector<string>& mat) {
    vector<ii> rob;
    FOR (i, 0, mat.size()) {
        FOR (j, 0, mat[i].size()) {
            if (mat[i][j] == '@') {
                rob.pb(ii(i, j));
            }
        }
    }

    queue<vector<ii>> q;
    unordered_set<string> v;

    q.push(rob);
    v.insert(getKey(rob));

    int it = -1;
    while (q.size()) {
        int ssize = q.size();
        it ++;
        while (ssize --) {
            vector<ii> top = q.front();
            q.pop();
            
            /*
            cout << it << " " << ssize << "  -  ";
            for (ii p : top) {
                cout << "[" << p.first << "," << p.second << "] - " ;
            }
            cout << endl;
            */
            
            if (isSolve(mat, top)) {
                return it;
            }

            for (ii move : MOVES) {
                vector<ii> next = findNext(mat, top, move);

                string key = getKey(next);
                if (v.find(key) != v.end()) {
                    continue;
                }
                
                q.push(next);
                v.insert(key);
            }
        }
        cout << it << " " << q.size() << " " << v.size() << endl;
    }
    cout << "aaa" << endl;

    return -1;
}

ll solve() {
    ll ans = 1;
    for (auto& [key, mat] : matrix) {
        ll r = runMat(mat);
        cout << ans << " " << r << endl << endl;
        ans = ans * r;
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
