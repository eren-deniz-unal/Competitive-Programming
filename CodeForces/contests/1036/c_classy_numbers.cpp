#include<bits/stdc++.h>
using namespace std;

#define ll long long
#define endl '\n'
#define LLMAX LONG_LONG_MAX
#define LLMIN LONG_LONG_MIN
const ll mod = (1e9) + 7;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rngNum(ll l, ll r){ return uniform_int_distribution<ll>(l, r)(rng); }

vector<ll> fac;
void calculateFac(){
    fac.assign(105, 1); 
    for(int i = 2 ; i < 100 ; i++){
        fac[i] = fac[i-1] * i;
    }
}

ll dupeOrderCount(ll num1, ll num2){
    if(num1 < 0 || num2 < 0) return 0;
    return (fac[num1 + num2] / (fac[num1] * fac[num2]));
}

ll classyNumCount(ll num){
    string sNum = to_string(num);
    ll left0 = sNum.size() - 3;
    ll leftOther = 3;
    ll curAns = 0;
    for(int i = 0 ; i < sNum.size() ; i++){
        ll curDigit = sNum[i]-'0';
        if(curDigit != 0){
            left0--;
            for(int bonus0Count = 0 ; bonus0Count <= leftOther ; bonus0Count++) curAns += pow(9, leftOther - bonus0Count) * dupeOrderCount((left0 + bonus0Count), (leftOther - bonus0Count));
            left0++;
            leftOther--;
            for(int bonus0Count = 0 ; bonus0Count <= leftOther ; bonus0Count++) curAns += (curDigit-1) * pow(9, leftOther - bonus0Count) * dupeOrderCount((left0 + bonus0Count), (leftOther - bonus0Count));
        }
        else{
            left0--;
        }
        if(leftOther == 0) break;
    }
    return curAns;
}

void solve(){
    ll num1, num2;
    cin>>num1>>num2;
    cout<<(classyNumCount(num2) - classyNumCount(num1-1))<<endl;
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

    calculateFac();
    while(testCaseCount--) solve();
    return 0;
}
