//tim duong di ngan nhat tu s --> t


#include <bits/stdc++.h>
using namespace std;
#define ll long long

vector<int> adj[1001];
bool visited[1001];

int parent[1001];
int dist[1001];

int n, m;

void nhap(){
    cin >> n >> m;

    for(int i = 0; i < m; i++){
        int x, y;
        cin >> x >> y;

        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    memset(visited, false, sizeof(visited));
    memset(parent, -1, sizeof(parent));
    memset(dist, 0, sizeof(dist));
}

void BFS(int s){

    queue<int> q;

    q.push(s);
    visited[s] = true;
    dist[s] = 0;

    while(!q.empty()){
        int x = q.front();
        q.pop();

        for(int y : adj[x]){
            if(!visited[y]){
                q.push(y);
                visited[y] = true;

                parent[y] = x;
                dist[y] = dist[x] + 1;
            }
        }
    }
}

void duongdi(int s, int t){

    if(dist[t] == -1){
        cout << "Khong co duong di";
        return;
    }

    vector<int> path;

    while(t != -1){
        path.push_back(t);
        t = parent[t];
    }

    reverse(path.begin(), path.end());

    cout << "Do dai duong di: " << dist[path.back()] << '\n';

    cout << "Duong di ngan nhat: ";

    for(int x : path){
        cout << x << ' ';
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    nhap();

    int s, t;
    cin >> s >> t;

    BFS(s);

    duongdi(s, t);

    return 0;
}
