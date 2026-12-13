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

unordered_set<int> dp;

struct Instructions {
    vector<int> digits;
    vector<int> mults;
    vector<int> divs;
    vector<ii> swaps;
    bool oct = false;
    bool back = false;
};

Instructions instructions;

void solveDp(int k, int num) {
    if (k == 3) {
        dp.insert(num);
        return;
    }
    
    if (dp.contains(num)) {
        return;
    }
    dp.insert(num);

    for (const int& d : instructions.digits) {
        solveDp(k + 1, num * 10 + d);
    }

    for (const int& m : instructions.mults) {
        solveDp(k + 1, num * m);
    }

    for (const int& d : instructions.divs) {
        solveDp(k + 1, num / d);
    }
    
    for (const ii& s : instructions.swaps) {
        string numStr = to_string(num);

        for (char& c : numStr) {
            if (c == s.first) {
                c = s.second;
            }
        }

        solveDp(k + 1, stoi(numStr));
    }

    if (instructions.oct) {
        int num2 = num;
        int octNum = 0;
        int mult = 1;
        while (num2 > 0) {
            octNum += (num2 % 8) * mult;
            num2 /= 8;
            mult *= 10;
        }

        solveDp(k + 1, octNum);
    }

    if (instructions.back) {
        solveDp(k + 1, num / 10);
    }
}

ll solve(vector<string> input) {
    dp.clear();

    for (const string& line : input) {
        if (line[1] == '*') {
            instructions.mults.pb(line[2] - '0');
        }
        else if (line[1] == '/') {
            instructions.divs.pb(line[2] - '0');
        }
        else if (line == "[oct]") {
            instructions.oct = true;
        }
        else if (line == "[bksp]") {
            instructions.back = true;
        }
        else if (line.find("->") != string::npos) {
            int a = line[1];
            int b = line[4];
            instructions.swaps.pb(ii(a, b));
        }
        else {
            instructions.digits.pb(line[1] - '0');
        }
    }

    solveDp(0, 0);

    ll ans = 0;
    for (const int& num : dp) {
        ans += num;
    }

    return ans;
}

int main() { _
    freopen("in", "r", stdin);
    freopen("out", "w", stdout);

    string line;
    vector<string> instructions;
    while (cin >> line) {
        instructions.pb(line);
    }

    cout << solve(instructions) << endl;

    return 0;
}
