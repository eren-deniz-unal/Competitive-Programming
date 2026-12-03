#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define LLMAX LONG_LONG_MAX
#define LLMIN LONG_LONG_MIN
const ll mod = (1e9) + 7;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rngNum(ll l, ll r){ return uniform_int_distribution<ll>(l, r)(rng); }

ll n, m, k, d, ans;
vector<vector<ll>> depths;
vector<vector<ll>> dp;

void solve(){
    cin>>n>>m>>k>>d;
    depths.assign(n, vector<ll>(m));
    dp.assign(n, vector<ll>(m, 0));
    ans = LLMAX;
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < m ; j++){
            cin>>depths[i][j];
        }
    }
    for(int i = 0 ; i < n ; i++){
        multiset<ll> pastAns;
        for(int j = 0 ; j < m ; j++){
            dp[i][j] = *(pastAns.begin()) + depths[i][j] + 1;
            if(j > d) pastAns.erase(pastAns.find(dp[i][j-d-1]));
            pastAns.insert(dp[i][j]);
        }
    }
    ll curSum = 0;
    for(int i = 0 ; i < n ; i++){
        curSum += dp[i][m-1];
        if(i+1 >= k){
            if(i+1 != k) curSum -= dp[i-k][m-1];
            ans = min(ans, curSum);
        }
    }
    cout<<ans<<endl;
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
    cin>>testCaseCount; //for test cases

    while(testCaseCount--) solve();
    return 0;
}
