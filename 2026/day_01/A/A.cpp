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

#define MAXN    100005
#define MAXK    1000000009
#define MOD     1000000007

int main() {
    freopen("in", "r", stdin);
    freopen("out", "w", stdout);

    long long num;
    unordered_map<long long, long long> nums;
    while (cin >> num) {
        nums[num] ++;
    }

    priority_queue<pll, vector<pll>, greater<pll>> pq;
    for (const auto& [k, v] : nums) {
        pq.push(pll(v, k));

        if (pq.size() >= 4) {
            pq.pop();
        }
    }

    ll ans = 1;
    while (pq.size()) {
        pll top = pq.top();
        pq.pop();
        
        ans *= top.second;
    }

    cout << ans << endl;

    return 0;
}
