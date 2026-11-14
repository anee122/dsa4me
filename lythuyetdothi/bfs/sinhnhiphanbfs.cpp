#include <bits/stdc++.h>
using namespace std;
#define ll long long

int n;

void Testcase(){
    cin >> n;
    queue<string> q;
    q.push(" ");

    while(!q.empty()){
        string s = q.front();
        q.pop();

        if(s.size() == n) cout << s << endl;
        if(s.size() < n){
            q.push(s + '0');
            q.push(s + '1');
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    Testcase();
    
    return 0;
}