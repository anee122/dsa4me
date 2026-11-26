#include <bits/stdc++.h>
using namespace std;

int root;
map<int,int> adjLeft, adjRight;

void levelOrder(int root){
    queue<int> q;
    q.push(root);
    while(!q.empty()){
        int u = q.front();
        q.pop();
        cout << u << " ";
        if(adjLeft.count(u))   /// có nút con trái
            q.push(adjLeft[u]);
        if(adjRight.count(u))  /// có nút con phải
            q.push(adjRight[u]);
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    cin >> T;
    while(T--){
        int n;
        cin >> n;
        adjLeft.clear();
        adjRight.clear();
        for(int i = 1; i <= n; i++){
            int u, v;
            char c;
            cin >> u >> v >> c;
            if(i == 1){
                root = u;
            }
            if(c == 'L')
                adjLeft[u] = v;
            else
                adjRight[u] = v;
        }
        levelOrder(root);
        cout << endl;   
    }
}