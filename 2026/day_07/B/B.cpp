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

struct Instruction;
unordered_map<string, ii> coordinates;
unordered_map<string, int> needsC;
unordered_map<string, vector<string>> needs;
unordered_map<string, Instruction> instructions;  

struct Instruction {
    int type;
    string name;
    ii p;
    string a, b;

    string solve(queue<Instruction>& q) {
        if (type == 0) {
            coordinates[name] = p;
        }
        else if (type == 1) {
            ii p2 = coordinates[a];
            coordinates[name] = ii(p.first + p2.first, p.second + p2.second);
        }

        else if (type == 2) {
            ii p2 = coordinates[a];
            ii p3 = coordinates[b];
            coordinates[name] = ii((p2.first + p3.first) / 2, (p2.second + p3.second) / 2);
        }

        for (const string& s : needs[name]) {
            needsC[s] --;
            if (needsC[s] == 0) {
                q.push(instructions[s]);
            }
        }

        return name;
    }
};



string solve() {
    queue<Instruction> q;

    for (const auto [s, c] : needsC) {
        if (c == 0) {
            q.push(instructions[s]);
        }
    }

    while (q.size()) {
        Instruction ins = q.front();
        q.pop();

        ins.solve(q);
        instructions.erase(ins.name);
    }

    ii res = coordinates["SHOVEL"];
    string ans = to_string(res.first) + "," + to_string(res.second);

    return ans;
}


ii splitCoord(string str) {
    vector<string> internal;
    stringstream ss(str);
    string tok;

    while (getline(ss, tok, ',')) {
        internal.pb(tok);
    }

    return ii(stoi(internal[0]), stoi(internal[1]));
}


void printM(const vector<vector<double>>& mat) {
    for (const vector<double>& line : mat) {
        for (int i = 0; i < line.size(); i ++) {
            cout << line[i] << "\t";

            if (i == line.size() - 2) {
                cout << "|\t";
            }
        }
        cout << endl;
    }
}

// Regresa el vector con los valores de cada variable.
// Si no es posible obtener solucion, regresa un vector vacio.
vector<double> gaussJordan(vector<vector<double>>& v) {
    int n = v.size();
    double val;
    FOR(i, 0, n) {
        if (v[i][i] == 0) {
            bool b = 1;
            FOR(j, i+1, n) {
                if (v[i][j] != 0) {
                    swap(v[i], v[j]);
                    b = 0;
                    break;
                }
            }
            if (b) return vector<double>();
        }

        val = v[i][i];
        FOR(j, i, n+1) {
            v[i][j] /= val;
        }

        FOR(k, 0, n) {
            if (i == k)     continue;
            val = -v[k][i];
            FOR(j, i, n+1) {
                v[k][j] += v[i][j] * val;
            }
        }
    }

    vector<double> vd(n);
    FOR(i, 0, n)    vd[i] = v[i][n];
    return vd;
}

void parseLine(string line) {
    unordered_map<string, int> ids;


    stringstream scin(line);

    string name;
    scin >> name;

    string ins;
    scin >> ins >> ins;

    if (ins == "at") {
        string p;
        scin >> p;
        ii cord = splitCoord(p);
        needsC[name] = 0;

        Instruction ins;
        ins.name = name;
        ins.p = cord;
        ins.type = 0;
        instructions[name] = ins;
    }
    else if (ins == "between") {
        string a, b;
        scin >> a >> b >> b;
        needsC[name] = 2; 
        needs[a].push_back(name);
        needs[b].push_back(name);

        Instruction ins;
        ins.name = name;
        ins.a = a;
        ins.b = b;
        ins.type = 2;
        instructions[name] = ins;
    }
    else {
        string p = ins, a;
        scin >> a >> a;
        ii cord = splitCoord(p);
        needsC[name] ++;
        needs[a].push_back(name);

        Instruction ins;
        ins.name = name;
        ins.p = cord;
        ins.a = a;
        ins.type = 1;
        instructions[name] = ins;
    }
}

pair<unordered_map<string, int>, unordered_map<int, string>> countVars(const vector<string>& lines) {
    unordered_map<string, int> sToId;
    unordered_map<int, string> idToS;
    
    string name;
    int id = 0;
    for (const string& line : lines) {
        stringstream scin(line);
        scin >> name;

        if (sToId.find(name) == sToId.end()) {
            sToId[name] = id;
            idToS[id] = name;
            id ++;
        }
    }
    
    return {sToId, idToS};
}

int solve(const vector<string>& lines) {
    int c = ;
}

int main() { _
    freopen("in", "r", stdin);
    freopen("out", "w", stdout);

    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        lines.pb(line);
    }

    cout << solve() << endl;

    return 0;
}
