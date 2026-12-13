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

#define MAXN    1005
#define MAXK    1000000009
#define MOD     1000000007

int N = 0;
bool mat[MAXN][MAXN];
vector<string> lines;

int solveLine(const string& line) {
    FOR(i, 1, line.size() + 1) {
        string s = line.substr(0, i);
        
        bool b = true;
        FOR(j, 0, line.size()) {
            if (line[j] == s[j % i]) {
                continue;
            }
            
            if (line[j] == '?') {
                continue;
            }

            if (s[j % i] == '?') {
                s[j % i] = line[j];
                continue;
            }

            b = false;
            break;
        }

        if (b) {
            return i;
        }
    }

    return 10000;
}

int solve() {
    int ans = 0;

    for (const string& line : lines) {
        ans += solveLine(line);
    }

    return ans;
}

int main() { _
    freopen("in", "r", stdin);
    freopen("out", "w", stdout);

    string line, s;
    while (cin >> line) {
        s += line;
    }

    lines.pb(s);
    cout << solve() << endl;

    return 0;
}
