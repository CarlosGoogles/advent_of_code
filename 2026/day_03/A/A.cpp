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


int countSquares(int r, int c) {
    int ans = 0;

    int mSize = min(N - r, N - c);
    FOR(i, 1, mSize + 1) {
        
        if (! mat[r + i][c]) {
            continue;
        }

        if (! mat[r][c + i]) {
            continue;
        }

        if (! mat[r + i][c + i]) {
            continue;
        }

        ans ++;
    }

    return ans;
}

int solve() {
    int ans = 0;

    FOR(i, 0, N) {
        FOR(j, 0, N) {
            if (! mat[i][j]) {
                continue;
            }
            
            ans += countSquares(i, j);
        }
    }

    return ans;
}

int main() { _
    freopen("in", "r", stdin);
    freopen("out", "w", stdout);

    string line;
    int r = 0;
    while (cin >> line) {
        N = line.size();
        int c = 0;
        for (const char cc : line) {
            mat[r][c ++] = (cc == '#');
        }

        r++;
    }

    cout << solve() << endl;

    return 0;
}
