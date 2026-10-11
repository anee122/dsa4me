#include <bits/stdc++.h>
using namespace std;
#define ll long long

void Combine(int Arr[],int L,int M,int R){
    int n1 = M - L + 1; 
    int n2 = R - M;     

    
    vector<ll> Left(n1);
    vector<ll> Right(n2);

    
    for (int i = 0; i < n1; i++) Left[i] = Arr[L + i];
    for (int j = 0; j < n2; j++) Right[j] = Arr[M + 1 + j];

    
    int i = 0; 
    int j = 0; 
    int k = L; 

    while (i < n1 && j < n2) {
        if (Left[i] <= Right[j]) {
            Arr[k] = Left[i];
            i++;
        } else {
            Arr[k] = Right[j];
            j++;
        }
        k++;
    }

    
    while (i < n1) {
        Arr[k] = Left[i];
        i++;
        k++;
    }

    
    while (j < n2) {
        Arr[k] = Right[j];
        j++;
        k++;
    }
}

void MergeSort(int Arr[],int L,int R){
    if(L < R){
        int M = (L + R)/2;
        MergeSort(Arr,L,M);
        MergeSort(Arr,M+1,R);
        Combine(Arr,L,M,R);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n; cin >> n;
    int a[1001];
    for(int i = 0;i < n;i++){
        cin >> a[i];
    }
    int L = 0;
    int R = n-1;
    
    MergeSort(a,L,R);

    for(int i = 0;i < n;i++) cout << a[i] << " ";
    return 0;
}