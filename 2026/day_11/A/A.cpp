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

ll solve() {
    ll acc = 2026;

    string aux, sign, minmax;
    ll num, num2;
    for (const string& line : instructions) {
        stringstream scin(line);
        cout << line << endl;

        scin >> aux >> aux >> aux >> sign;

        if (sign == "-") {
            num = stoll(aux);
            scin >> aux;
        }
        else {
            scin >> num;
        }
        
        bool skip = false;
        while (scin >> aux) {
            scin >> aux >> minmax >> num2;
            if (minmax == "<") {
                if (acc >= num2) {
                    skip = true;
                    break;
                }
            }
            else if (minmax == ">") {
                if (acc <= num2) {
                    skip = true;
                    break;
                }
            }
        }
        
        if (skip)   continue;
        
        if (sign == "-") {
            acc = num - acc;
        }
        else {
            acc += num;
        }

        cout << acc << endl;
    }

    return acc;
}

int main() { _
    read();

    cout << solve() << endl;

    return 0;
}
