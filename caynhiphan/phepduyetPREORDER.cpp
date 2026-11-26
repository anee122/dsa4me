#include <bits/stdc++.h>
using namespace std;
#define ll long long

//TODO
//cach 1: su dung map

int root;

map<int,int> adjLeft, adjRight;


void preOrder(int u){
    cout << u << " ";
    if(adjLeft.count(u))   /// có nút con trái
        preOrder(adjLeft[u]);
    if(adjRight.count(u))  /// có nút con phải
        preOrder(adjRight[u]);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;cin >> T;
    while(T--){
        int n; cin >> n;
        adjLeft.clear();
        adjRight.clear();

        for(int i = 1;i <= n;i++){
            int u,v;
            cin >> u >> v;
            char c; cin >> c;

            if(i == 1) root = u;
            if(c == 'L') adjLeft[u] = v;
            else adjRight[u] = v;
        }

        preOrder(root);
        cout << endl;
        
    }
    
    return 0;
}