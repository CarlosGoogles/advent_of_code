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

#define MAXN    30000000
#define MAXK    1000000009
#define MOD     1000000007


string seed;
int start, len;

ll calcP() {
    ll NUM = 14142135LL;
    ll M = 100000000000000LL;
    ll diff = M - NUM * (NUM + 1LL) / 2LL + start;

    ll p = 2LL * (NUM + 1LL) - diff;

    return p;
}

string solve() {
    string s = seed;
    int i = 0;
    while (s.length() < MAXN) {
        for (int j = i+i, k = i + 1; k; k --, j --) {
            s += s[j];
        }
        
        i ++;
    }
    // cout << s << endl;

    string ans = "";
    ll p = calcP();

    p += 4;
    while (len --) {
        ans += s[p --];
    }

    return ans;
}

void read() {
    string line, dummy;
    getline(cin, line);
    stringstream scin(line);
    scin >> dummy >> seed;

    getline(cin, line);
    scin = stringstream(line);
    scin >> dummy >> dummy >> start;

    getline(cin, line);
    scin = stringstream(line);
    scin >> dummy >> dummy >> len;
}

int main() { _
    freopen("in", "r", stdin);
    freopen("out", "w", stdout);
    read();

    cout << solve() << endl;

    return 0;
}
