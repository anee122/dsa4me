#include <bits/stdc++.h>
using namespace std;
#define ll long long

const int MAXN = 100005;
int key[MAXN], L[MAXN], R[MAXN];
int soNut, goc;

int taoNut(int x) {
    ++soNut;
    key[soNut] = x; L[soNut] = R[soNut] = 0;
    return soNut;
}

void chen(int x) {
    if (goc == 0) { goc = taoNut(x); return; }
    int u = goc;
    while (true) {
        if (x < key[u]) {
            if (L[u] == 0) { L[u] = taoNut(x); return; }
            u = L[u];
        } else {                                  
            if (R[u] == 0) { R[u] = taoNut(x); return; }
            u = R[u];
        }
    }
}


int st[MAXN];
void inLa() {
    int top = 0, u = goc;
    while (u != 0 || top > 0) {
        while (u != 0) { st[++top] = u; u = L[u]; }
        u = st[top--];
        if (L[u] == 0 && R[u] == 0) cout << key[u] << ' ';
        u = R[u];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, x;
        cin >> n;
        soNut = 0; goc = 0;                       
        for (int i = 1; i <= n; i++) { cin >> x; chen(x); }
        inLa();
    }
    return 0;
}