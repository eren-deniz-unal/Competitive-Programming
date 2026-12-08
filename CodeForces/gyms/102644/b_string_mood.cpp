#include<bits/stdc++.h>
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
    ll y, x;

    matrix(ll createY, ll createX, vector<vector<ll>> createVals = {}){
        y = createY;
        x = createX;
        if(!createVals.empty()) vals = createVals;
        else vals.assign(y, vector<ll>(x, 0));
    }
};

const matrix errorMatrix1(1, 1, {{-1}});
const matrix errorMatrix2(1, 1, {{-2}});

ll n;

matrix multiplyMatrix(const matrix& matrix1, const matrix& matrix2){
    if(matrix1.x != matrix2.y) return errorMatrix1;
    matrix resultMatrix(matrix1.y, matrix2.x);
    ll multSize = matrix1.x;
    for(int j = 0 ; j < resultMatrix.x ; j++){
        for(int i = 0 ; i < resultMatrix.y ; i++){
            for(int k = 0 ; k < multSize ; k++){
                (resultMatrix.vals[i][j] += matrix1.vals[i][k] * matrix2.vals[k][j]) %= mod;
            }
        }
    }
    return resultMatrix;
}

matrix matrixPow(matrix matrix1, ll exp){
    if(matrix1.x != matrix1.y) return errorMatrix2;
    matrix resultMatrix(matrix1.y, matrix1.x, {{1, 0}, {0, 1}});
    while(exp){
        if(exp & 1){
            resultMatrix = multiplyMatrix(resultMatrix, matrix1);
        }
        matrix1 = multiplyMatrix(matrix1, matrix1);
        exp >>= 1;
    }
    return resultMatrix;
}

void solve(){
    cin>>n;
    matrix transitionMatrix(2, 2, {{19, 6}, {7, 20}});
    matrix baseMatrix(2, 1, {{1}, {0}});
    matrix ansMatrix = multiplyMatrix(matrixPow(transitionMatrix, n), baseMatrix);
    cout<<ansMatrix.vals[0][0];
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
