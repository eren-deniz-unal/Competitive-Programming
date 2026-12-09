#include<bits/stdc++.h>
#include<cassert>
using namespace std;

#define ll long long
#define endl '\n'
#define LLMAX LONG_LONG_MAX
#define LLMIN LONG_LONG_MIN
const ll mod = (1e9) + 7;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rngNum(ll l, ll r){ return uniform_int_distribution<ll>(l, r)(rng); }

struct matrix{
    vector<vector<ll>> vals;
    ll n, m;

    matrix(ll createN, ll createM){
        n = createN, m = createM, vals = vector<vector<ll>>(n, vector<ll>(m, 0));
    }
    matrix(ll createN, ll createM, const vector<vector<ll>>& createVals){
        n = createN, m = createM, vals = createVals;
        assert(n == vals.size());
        for(int i = 0 ; i < n ; i++) assert(m == vals[i].size());
    }

    matrix operator*(const matrix& matrix2) const {
        assert(m == matrix2.n);
        matrix resultMatrix(n, matrix2.m);
        for(int i = 0 ; i < resultMatrix.n ; i++){
            for(int k = 0 ; k < m ; k++){
                for(int j = 0 ; j < resultMatrix.m ; j++){
                    resultMatrix.vals[i][j] += vals[i][k] * matrix2.vals[k][j];
                    resultMatrix.vals[i][j] = resultMatrix.vals[i][j] % mod; //for modulo
                    if(resultMatrix.vals[i][j] < 0) resultMatrix.vals[i][j] += mod; //for modulo
                }
            }
        }
        return resultMatrix;
    }

    matrix& operator*=(const matrix& matrix2){
        return *this = *this * matrix2;
    }

    matrix mpow(ll exp) const {
        assert(m == n);
        matrix resultMatrix(n, m);
        for(int i = 0 ; i < resultMatrix.m ; i++) resultMatrix.vals[i][i] = 1;
        matrix powerMatrix = *this;
        while(exp){
            if(exp & 1){
                resultMatrix = resultMatrix * powerMatrix;
            }
            powerMatrix = powerMatrix * powerMatrix;
            exp >>= 1;
        }
        return resultMatrix;
    }
};

void solve(){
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
