#include <bits/stdc++.h>
using namespace std;
#define ll long long

//top-down
//vidu : baitoan fibo
ll memo[93];

ll fib(int n){
    if(n <= 1) return n;
    if(memo[n] != -1) return memo[n];
    return memo[n] = fib(n-1) + fib(n-2);
}



int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    //top-down
    memset(memo , -1 ,sizeof(memo));
    int n;
    cin >> n;
    cout << fib(n);
    return 0;
}