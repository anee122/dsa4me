#include <bits/stdc++.h>
using namespace std;
#define ll long long

int a[1001][1001];

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int m,n;cin >> n >> m;
    for(int i = 1;i <= m;i++){
        int x,y;
        cin >> x >> y;
        a[x][y] = a[y][x] = 1;
    }

    for(int i = 1;i <= n;i++){
        for(int j = 1;j <= n;j++){
            cout << a[i][j] << " ";
        }
        cout << endl;
    }

    
    return 0;
}