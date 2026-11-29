#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define LLMAX LONG_LONG_MAX
#define LLMIN LONG_LONG_MIN
const ll mod = (1e9) + 7;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rngNum(ll l, ll r){ return uniform_int_distribution<ll>(l, r)(rng); }

ll n, k, ans = 0;
vector<ll> brackets, vals;
vector<vector<ll>> dp;

void solve(){
    cin>>n>>k;
    brackets.resize(n);
    vals.resize(n);
    dp.resize(n+1, vector<ll>(n+1, 0));
    for(int i = 0 ; i < n ; i++){
        cin>>vals[i];
    }
    for(int i = 0 ; i < n ; i++){
        cin>>brackets[i];
    }

    for(int i = 0 ; i < n-1 ; i++){
        if(brackets[i] == brackets[i+1]-k) dp[i][i+1] = max((ll)0, vals[i] + vals[i+1]);
        ans = max(ans, dp[i][i+1]);
    }

    for(int ijSize = 3 ; ijSize <= n ; ijSize++){
        for(int i = 0 ; i < n ; i++){
            ll j = i + ijSize-1;
            if(j >= n) break;

            for(int split = i+1 ; split <= j ; split++){
                ll leftRangeDP = dp[i+1][split-1];
                ll rightRangeDP = dp[split+1][j];
                ll edgeSum = vals[i] + vals[split];
                if(edgeSum < 0 || brackets[i] != brackets[split]-k) edgeSum = 0;
                dp[i][j] = max(dp[i][j], max(leftRangeDP + edgeSum, rightRangeDP + edgeSum));
                dp[i][j] = max(dp[i][j], leftRangeDP + rightRangeDP + edgeSum);
            }
            
            dp[i][j] = max(dp[i][j], dp[i+1][j]);
            dp[i][j] = max(dp[i][j], dp[i][j-1]);
            dp[i][j] = max(dp[i][j], dp[i+1][j-1]);
            ans = max(ans, dp[i][j]);
        }
    }
    cout<<ans;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout<<fixed<<setprecision(10); // set cout to print up to 10 digits of precision

    if(fopen("name.in", "r")){
        freopen("name.in", "r", stdin);
        freopen("name.out", "w", stdout);
    } //for usaco site

    ll testCaseCount = 1;
    //cin>>testCaseCount; //for test cases

    while(testCaseCount--) solve();
    return 0;
}
