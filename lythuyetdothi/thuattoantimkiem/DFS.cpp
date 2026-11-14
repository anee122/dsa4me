//depth-first-search : thuat toan tim kiem theo chieu sau
//duyet do thi (tim kiem tren do thi)
//la thuat toan de quy
#include <bits/stdc++.h>
using namespace std;
#define ll long long

//danhsachke
vector<int> ke[1001];
bool visited[1001]; // danh dau
int n,m,s;
//n : dinh
//m : canh
//s : dinh bat dau cua thuat toan

void dfs(int u){
    cout << u << " ";
    visited[u] = true;
    for(int v : ke[u]){
        if(!visited[v]){
            dfs(v);
        }
    }
}


void input(){
    cin >> n >> m >> s;
    for(int i = 0;i < m;i++){
        int x,y;cin >> x >> y;
        ke[x].push_back(y);
        ke[y].push_back(x);
    }
    // day la ham su dung khi tim kiem tu nhanh co chi so dinh nho nhat
    //vd : 1 co 2 nhanh la 3 va 2 thi se tim nhanh 2 trc thay vi tim nhanh 3 nhu bthg
    for(int i = 1;i <= n;i++){
        sort(ke[i].begin(),ke[i].end());
    }
    memset(visited, false ,sizeof(visited));
}






int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    input();
    dfs(s);
    return 0;
}