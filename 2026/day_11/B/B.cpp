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

vector<string> instructions;

void read() {
    string line;
    while (getline(cin, line)) {
        instructions.pb(line);
    }
}

struct Instruction {
    ll num1;
    bool sum;

    int less;
    ll num2;

    Instruction(ll numA, bool sumA, int lessA, ll numB) : num1(numA), sum(sumA), less(lessA), num2(numB) {

    }

    ll getNum(ll acc) {
        if (sum) {
            return acc - num1;
        }
        else {
            return num1 - acc;
        }
    }

    bool fits(ll num) {
        if (less == 1) { // <
            return num < num2;
        }
        else if (less == 2) { // >
            return num > num2;
        }

        return false;
    }

    vector<ll> Calc(ll acc) {
        ll val1 = getNum(acc);

        if (less == 0) {
            return vector<ll> { val1 };
        }

        vector<ll> ret;

        bool fit1 = fits(val1);
        bool fit2 = !fits(acc);
        if (fit1) {
            ret.pb(val1);
        }
        if (fit2) {
            ret.pb(acc);
        }

        return ret;
    }
}; 

unordered_set<ll> sol;
unordered_set<ll> visited[200];
vector<Instruction> v;

void solveDP(int k, ll acc) {
    cout << k << " " << acc << endl;
    if (k == v.size()) {
        cout << "aaa" << endl;
        sol.insert(acc);
        return;
    }

    if (visited[k].find(acc) != visited[k].end()) {
        cout << "bbb" << endl;
        return;
    }

    visited[k].insert(acc);
    vector<ll> pos = v[k].Calc(acc);

    for (ll num : pos) {
        solveDP(k + 1, num);
    }
}

ll solve() {
    reverse(instructions.begin(), instructions.end());

    string aux, sign, minmax;
    ll num1, num2;
    bool sum;
    int less;
    for (const string& line : instructions) {
        stringstream scin(line);
        cout << line << endl;

        scin >> aux >> aux >> aux >> sign;

        if (sign == "-") {
            num1 = stoll(aux);
            scin >> aux;
            sum = false;
        }
        else {
            scin >> num1;
            sum = true;
        }
        
        bool skip = false;
        if (scin >> aux) {
            scin >> aux >> minmax >> num2;
            if (minmax == "<") {
                less = 1;
            }
            else if (minmax == ">") {
                less = 2;
            }
        }
        else {
            less = 0;
        }
        
        v.pb(Instruction(num1, sum, less, num2));
    }

    solveDP(0, 2026);

    return sol.size();
}

int main() { _
    read();

    cout << solve() << endl;

    return 0;
}
