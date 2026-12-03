#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define LLMAX LONG_LONG_MAX
#define LLMIN LONG_LONG_MIN
const ll mod = (1e9) + 7;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rngNum(ll l, ll r){ return uniform_int_distribution<ll>(l, r)(rng); }

ll n;
vector<ll> arr;

void solve(){
    cin>>n;
    ll arrSum = 0;
    ll arrMax = 0;
    arr.resize(n);
    for(int i = 0 ; i < n ; i++){
        cin>>arr[i];
        arrSum += arr[i];
        arrMax = max(arrMax, arr[i]);
    }
    if(arrMax > arrSum - arrMax) cout<<"T"<<endl;
    else if(arrSum % 2 == 0) cout<<"HL"<<endl;
    else cout<<"T"<<endl;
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
