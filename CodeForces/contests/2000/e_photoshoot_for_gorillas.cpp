#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define LLMAX LONG_LONG_MAX
#define LLMIN LONG_LONG_MIN
const ll mod = (1e9) + 7;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rngNum(ll l, ll r){ return uniform_int_distribution<ll>(l, r)(rng); }

ll n, m, k, w, ans;
vector<ll> arr;
vector<ll> sideN;
vector<ll> sideM;
vector<ll> freq;

void solve(){
    cin>>n>>m>>k>>w;
    ans = 0;
    arr.resize(w);
    sideN.resize(n);
    sideM.resize(m);
    freq.assign(k*k+10, 0);
    for(int i = 0 ; i < w ; i++){
        cin>>arr[i];
    }
    sideN[0] = 1;
    sideM[0] = 1;
    ll incStop = min(k, n - k + 1), decStart = max(k, n - k + 1);
    for(int i = 1 ; i < n ; i++){
        if(i+1 > decStart) sideN[i] = sideN[i-1]-1;
        else if(i+1 <= incStop) sideN[i] = sideN[i-1]+1;
        else sideN[i] = sideN[i-1];
    }
    incStop = min(k, m - k + 1), decStart = max(k, m - k + 1);
    for(int j = 1 ; j < m ; j++){
        if(j+1 > decStart) sideM[j] = sideM[j-1]-1;
        else if(j+1 <= incStop) sideM[j] = sideM[j-1]+1;
        else sideM[j] = sideM[j-1];
    }
    for(int i = 0 ; i < n ; i++){
        for(int j = 0 ; j < m ; j++){
            freq[sideN[i] * sideM[j]]++;
        }
    }
    sort(arr.begin(), arr.end());
    reverse(arr.begin(), arr.end());
    ll freqIndex = k*k+5;

    for(int i = 0 ; i < w ; i++){
        while(freq[freqIndex] == 0){
            freqIndex--;
        }
        ans += arr[i] * freqIndex;
        freq[freqIndex]--;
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
