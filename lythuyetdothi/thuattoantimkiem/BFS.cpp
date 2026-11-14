// thuat toan tim kiem theo chieu rong
//breadth-first-search

#include <bits/stdc++.h>
using namespace std;
#define ll long long

vector<int> adj[1001]; //danh sach ke
bool visited[1001];

void BFS(int u){
    queue<int> q;
    q.push(u);
    visited[u] = true;
    while(!q.empty()){
        int x = q.front(); q.pop;
        cout << x << ' ';
        for(int y : adj[x]){
            if(!visited[y]){
                q.push(y);
                visited[y] = true;
            }
        }
    }

}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    return 0;
}