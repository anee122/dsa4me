#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    stack<int> st;
    st.push(10);
    st.push(20);
    st.push(30);
    cout << st.top() << '\\n'; // 30
    st.pop();
    cout << st.top() << '\\n'; // 20
    cout << st.size() << '\\n'; // 2
    cout << st.empty() << '\\n'; // 0: khong rong

    
    return 0;
}