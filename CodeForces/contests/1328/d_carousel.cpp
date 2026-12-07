#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define LLMAX LONG_LONG_MAX
#define LLMIN LONG_LONG_MIN
const ll mod = (1e9) + 7;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rngNum(ll l, ll r){ return uniform_int_distribution<ll>(l, r)(rng); }

ll n, maxColor;
vector<ll> arr;
vector<ll> colors;

void solve(){
    cin>>n;
    maxColor = 1;
    arr.resize(n);
    colors.resize(n);
    for(int i = 0 ; i < n ; i++){
        cin>>arr[i];
        if(i != 0 && arr[i] != arr[i-1]) maxColor = 3;
    }
    if(maxColor == 1){
        cout<<endl<<1<<endl;
        for(int i = 0 ; i < n ; i++){
            cout<<1<<" ";
        }
        return;
    }
    ll sameIndex = 0;
    if(arr[0] == arr[n-1]) maxColor = 2;
    for(int i = 1 ; i < n ; i++){
        if(arr[i] == arr[i-1]){
            maxColor = 2;
            sameIndex = i;
            break;
        }
    }
    if(n%2 == 0){
        maxColor = 2;
        for(int i = 0 ; i < n ; i++) colors[i] = (i%2)+1;
    }
    else{
        if(maxColor == 2){
            int i = 0;
            for(; i < sameIndex ; i++){
                colors[i] = (i%2)+1;
            }
            if(sameIndex == 0){
                sameIndex = n;
                colors[n-1] = 1;
            }
            colors[i] = colors[sameIndex-1];
            i++;
            for(; i < n ; i++){
                colors[i] = (colors[i-1]%2) + 1;
            }
        }
        else{
            for(int i = 0 ; i < n-1 ; i++){
                colors[i] = (i%2)+1;
            }
            colors[n-1] = 3;
        }
    }

    cout<<endl<<maxColor<<endl;
    for(int i = 0 ; i < n ; i++){
        cout<<colors[i]<<" ";
    }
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