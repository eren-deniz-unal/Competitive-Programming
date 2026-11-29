#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define LLMAX LONG_LONG_MAX
#define LLMIN LONG_LONG_MIN
const ll mod = (1e9) + 7;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rngNum(ll l, ll r){ return uniform_int_distribution<ll>(l, r)(rng); }

ll n, ans = 0;
vector<ll> arr;
vector<vector<ll>> dp;

void solve(){
    cin>>n;
    arr.resize(n);
    dp.resize(n+2, vector<ll>(n+2, -1));
    for(int i = 0 ; i < n ; i++){
        cin>>arr[i];
    }

    for(int i = 0 ; i < n ; i++){
        dp[i][i] = arr[i];
        ans = max(ans, arr[i]);
    }

    for(int ijSize = 2 ; ijSize <= n ; ijSize++){
        for(int i = 0 ; i < n ; i++){
            ll j = i + ijSize-1;
            if(j >= n) break;
            for(int split = i ; split < j ; split++){
                ll leftRangeDP = dp[i][split];
                ll rightRangeDp = dp[split+1][j];
                if(leftRangeDP == rightRangeDp && leftRangeDP != -1) dp[i][j] = max(dp[i][j], leftRangeDP + 1);
                ans = max(ans, dp[i][j]);
            }
        }
    } 
    cout<<ans;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout<<fixed<<setprecision(10); // set cout to print up to 10 digits of precision

    if(fopen("248.in", "r")){
        freopen("248.in", "r", stdin);
        freopen("248.out", "w", stdout);
    } //for usaco site

    ll testCaseCount = 1;
    //cin>>testCaseCount; //for test cases

    while(testCaseCount--) solve();
    return 0;
}
