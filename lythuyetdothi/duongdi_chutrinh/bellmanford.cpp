//tim duong di ngan nhat
//thuat toan bellmanford

#include<bits/stdc++.h>
using namespace std;
#define ll long long

struct Edge{
	int u ,v ,c;
};

int n,m,st;
const int infi = 1000000000;
int dist[1001],parent[1001];
Edge E[100001];

void bellmanford(){
	for(int i = 1;i <= n;i++){
		dist[i] = infi;
		parent[i] = -1;
	}
	dist[st] = 0;
	
	for(int i = 1;i <= n-1;i++){
		bool charged = false;
		for(int j = 1;j <= 2*m; j++){
			int u = E[j].u , v = E[j].v , c = E[j].c;
			
			if(dist[u]!=infi && dist[u] + c < dist[v]){
				dist[v] = dist[u] + c;
				parent[v] = u;
				charged = true;
			}
		}
		if(!charged) break;
	}
	
	for(int i = 1;i <= n;i++){
		cout << dist[i] << " ";
	}
	cout << endl;
}

int main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	int T = 1;
	cin >> T;
	while(T--){
		cin >> n >> m >> st;
		
		for(int i = 1; i <= m;i++){
			int u,v,c; cin >> u >> v >> c;
			E[2*i-1] = {u,v,c};
			E[i*2] = {v,u,c};
		}
		bellmanford();
	}

	return 0;
}
