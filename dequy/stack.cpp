#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    stack<int> s;                                 // push, pop, top, empty, size
    s.push(1); s.push(2); s.push(3);
    cout << s.top() << " " << s.size() << endl;   // 3 3
    s.pop();                                      // pop() KHÔNG trả về giá trị → lấy top() trước

    queue<int> q;                                 // push, pop, front, back, empty, size
    q.push(1); q.push(2); q.push(3);
    cout << q.front() << " " << q.back() << endl; // 1 3

    deque<int> d;                                 // push_front/back, pop_front/back, front, back, [i]
    d.push_back(1); d.push_front(0); d.push_back(2);
    cout << d.front() << " " << d.back() << " " << d[1] << endl;   // 0 2 1
    return 0;
}
