# TỔNG HỢP CÁC DẠNG BÀI NGĂN XẾP (STACK) – HÀNG ĐỢI (QUEUE) – C++

> Mỗi dạng gồm: **nhận dạng → ý tưởng → độ phức tạp → code mẫu C++ hoàn chỉnh**.
> Code viết theo phong cách C-style (mảng toàn cục, hàm `push`, `pop`...), phần ứng dụng dùng STL cho gọn. Mỗi đoạn là một chương trình độc lập, đã biên dịch thử với `g++ -std=c++17`.

## Mục lục

1. [Khái niệm, so sánh, độ phức tạp](#1-khái-niệm-so-sánh-độ-phức-tạp)
2. [Ngăn xếp: các cách cài đặt](#2-ngăn-xếp-các-cách-cài-đặt)
3. [Ngăn xếp: các dạng bài kinh điển](#3-ngăn-xếp-các-dạng-bài-kinh-điển)
4. [Hàng đợi: các cách cài đặt](#4-hàng-đợi-các-cách-cài-đặt)
5. [Hàng đợi: các dạng bài kinh điển](#5-hàng-đợi-các-dạng-bài-kinh-điển)
6. [Hàng đợi ưu tiên (Priority Queue / Heap)](#6-hàng-đợi-ưu-tiên)
7. [Ngăn xếp / hàng đợi đơn điệu – tổng kết](#7-ngăn-xếp--hàng-đợi-đơn-điệu--tổng-kết)
8. [Bảng nhận dạng đề bài](#8-bảng-nhận-dạng-đề-bài)
9. [Lỗi sinh viên hay mắc](#9-lỗi-sinh-viên-hay-mắc)

---

# 1. KHÁI NIỆM, SO SÁNH, ĐỘ PHỨC TẠP

## 1.1 Định nghĩa

| | Ngăn xếp (Stack) | Hàng đợi (Queue) | Hàng đợi hai đầu (Deque) | Hàng đợi ưu tiên |
|---|---|---|---|---|
| Nguyên tắc | **LIFO** – vào sau, ra trước | **FIFO** – vào trước, ra trước | thêm/xoá ở **cả hai đầu** | ra theo **độ ưu tiên** |
| Thêm | `push` (đỉnh) | `push` / `enqueue` (cuối) | `push_front`, `push_back` | `push` |
| Lấy | `pop` (đỉnh) | `pop` / `dequeue` (đầu) | `pop_front`, `pop_back` | `pop` (phần tử ưu tiên nhất) |
| Xem | `top` | `front` (và `back`) | `front`, `back` | `top` |
| Hình dung | chồng đĩa | xếp hàng mua vé | cả hai | phòng cấp cứu |

## 1.2 Độ phức tạp

| Thao tác | Stack | Queue (vòng/liên kết) | Deque | Priority queue |
|---|---|---|---|---|
| push | O(1) | O(1) | O(1) | O(log n) |
| pop | O(1) | O(1) | O(1) | O(log n) |
| top/front | O(1) | O(1) | O(1) | O(1) |
| tìm phần tử bất kỳ | O(n) | O(n) | O(1) với `[]` | O(n) |

## 1.3 Khi nào dùng

- **Stack**: đệ quy / gọi hàm (call stack), undo–redo, đối sánh ngoặc, biểu thức, duyệt DFS, quay lui, đảo ngược, "phần tử lớn/nhỏ hơn gần nhất" (stack đơn điệu).
- **Queue**: BFS, lập lịch (round-robin), bộ đệm (buffer), mô phỏng xếp hàng, luồng dữ liệu, cửa sổ trượt (deque đơn điệu).
- **Priority queue**: Dijkstra, Prim, Huffman, K phần tử lớn nhất, lập lịch theo ưu tiên, trung vị luồng.

## 1.4 STL nhanh

```cpp
#include <iostream>
#include <stack>
#include <queue>
#include <deque>
using namespace std;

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
```

> **Lưu ý quan trọng**: `pop()` của `stack`, `queue`, `priority_queue` là hàm `void`. Muốn lấy giá trị: đọc `top()`/`front()` **trước**, rồi `pop()`. Gọi `top()`/`pop()` trên cấu trúc rỗng là **hành vi không xác định** (thường crash).

---

# 2. NGĂN XẾP: CÁC CÁCH CÀI ĐẶT

## Dạng 2.1: Cài đặt bằng mảng (có kiểm tra tràn / rỗng)

```cpp
#include <iostream>
using namespace std;

const int MAXN = 100;
int st[MAXN], top_ = -1;

bool rong() { return top_ == -1; }
bool day()  { return top_ == MAXN - 1; }
bool push(int x) { if (day()) return false; st[++top_] = x; return true; }
bool pop(int &x) { if (rong()) return false; x = st[top_--]; return true; }
int peek() { return st[top_]; }

int main() {
    for (int i = 1; i <= 3; i++) push(i);
    cout << peek() << endl;                          // 3
    int x;
    while (pop(x)) cout << x << " ";                 // 3 2 1
    cout << endl;
    cout << pop(x) << endl;                          // 0 (rỗng: pop thất bại, không crash)
    return 0;
}
```

## Dạng 2.2: Cài đặt bằng danh sách liên kết (không giới hạn kích thước)

`push`/`pop` ở **đầu danh sách**.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *next; };
Node *top_ = NULL;

void push(int x) { top_ = new Node{x, top_}; }
bool pop(int &x) {
    if (!top_) return false;
    Node *p = top_; x = p->data; top_ = p->next; delete p;
    return true;
}
bool rong() { return top_ == NULL; }

int main() {
    for (int i = 1; i <= 3; i++) push(i * 10);
    int x;
    while (pop(x)) cout << x << " ";                 // 30 20 10
    cout << endl;
    return 0;
}
```

## Dạng 2.3: Stack có `getMin()` trong O(1) (Min Stack)

Mỗi phần tử lưu kèm **min tính đến phần tử đó**.

```cpp
#include <iostream>
#include <stack>
#include <algorithm>
using namespace std;

struct MinStack {
    stack<pair<int,int>> st;                         // (giá trị, min hiện tại)
    void push(int x) { st.push({x, st.empty() ? x : min(x, st.top().second)}); }
    void pop() { st.pop(); }
    int top() { return st.top().first; }
    int getMin() { return st.top().second; }
};
int main() {
    MinStack s;
    s.push(-2); s.push(0); s.push(-3);
    cout << s.getMin() << " ";                       // -3
    s.pop();
    cout << s.top() << " " << s.getMin() << endl;    // 0 -2
    return 0;
}
```

## Dạng 2.4: Hai ngăn xếp trong một mảng

Hai stack mọc **từ hai đầu mảng vào giữa** → chỉ tràn khi mảng thật sự đầy.

```cpp
#include <iostream>
using namespace std;

const int N = 6;
int a[N], top1 = -1, top2 = N;

bool push1(int x) { if (top1 + 1 == top2) return false; a[++top1] = x; return true; }
bool push2(int x) { if (top2 - 1 == top1) return false; a[--top2] = x; return true; }
int pop1() { return a[top1--]; }
int pop2() { return a[top2++]; }

int main() {
    push1(1); push1(2); push1(3);
    push2(10); push2(20);
    cout << pop1() << " " << pop2() << endl;         // 3 20
    cout << push1(4) << push1(5) << push1(6) << endl;// 111 (sau 2 lần pop, còn 3 chỗ trống)
    return 0;
}
```

## Dạng 2.5: Đảo xâu, đảo ngăn xếp và sắp xếp ngăn xếp bằng đệ quy

Dùng chính **ngăn xếp gọi hàm** làm ngăn xếp phụ.

```cpp
#include <iostream>
#include <stack>
#include <string>
using namespace std;

void chenDay(stack<int> &s, int x) {
    if (s.empty()) { s.push(x); return; }
    int t = s.top(); s.pop();
    chenDay(s, x);
    s.push(t);
}
void daoStack(stack<int> &s) {
    if (s.empty()) return;
    int t = s.top(); s.pop();
    daoStack(s);
    chenDay(s, t);
}
void chenSapXep(stack<int> &s, int x) {              // giữ đỉnh là phần tử lớn nhất
    if (s.empty() || s.top() <= x) { s.push(x); return; }
    int t = s.top(); s.pop();
    chenSapXep(s, x);
    s.push(t);
}
void sapXep(stack<int> &s) {
    if (s.empty()) return;
    int t = s.top(); s.pop();
    sapXep(s);
    chenSapXep(s, t);
}
void in(stack<int> s) { while (!s.empty()) { cout << s.top() << " "; s.pop(); } cout << endl; }

int main() {
    string str = "Hello", kq;
    stack<char> c;
    for (char x : str) c.push(x);
    while (!c.empty()) { kq += c.top(); c.pop(); }
    cout << kq << endl;                              // olleH

    stack<int> s;
    for (int x : {3, 1, 4, 2}) s.push(x);
    in(s);                                           // 2 4 1 3 (đỉnh → đáy)
    daoStack(s); in(s);                              // 3 1 4 2
    sapXep(s); in(s);                                // 4 3 2 1
    return 0;
}
```

---

# 3. NGĂN XẾP: CÁC DẠNG BÀI KINH ĐIỂN

## Dạng 3.1: Kiểm tra dãy ngoặc hợp lệ; độ dài dãy ngoặc hợp lệ dài nhất

- **Hợp lệ**: gặp ngoặc mở → push; ngoặc đóng → phải khớp với đỉnh; cuối cùng stack rỗng. O(n).
- **Dãy hợp lệ dài nhất**: stack lưu **chỉ số**, đặt sẵn `-1` làm mốc.

```cpp
#include <iostream>
#include <stack>
#include <string>
#include <algorithm>
using namespace std;

bool hopLe(const string &s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push(c);
        else if (c == ')' || c == ']' || c == '}') {
            if (st.empty()) return false;
            char t = st.top(); st.pop();
            if ((c == ')' && t != '(') || (c == ']' && t != '[') || (c == '}' && t != '{')) return false;
        }
    }
    return st.empty();
}
int dauNgoacDaiNhat(const string &s) {
    stack<int> st; st.push(-1);
    int best = 0;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '(') st.push(i);
        else {
            st.pop();
            if (st.empty()) st.push(i);              // ')' thừa → mốc mới
            else best = max(best, i - st.top());
        }
    }
    return best;
}
int main() {
    cout << hopLe("{[()]}") << hopLe("([)]") << hopLe("((") << endl;    // 100
    cout << dauNgoacDaiNhat("(()") << " " << dauNgoacDaiNhat(")()())") << endl;   // 2 4
    return 0;
}
```

## Dạng 3.2: Chuyển biểu thức trung tố → hậu tố (Shunting-yard)

Toán hạng → xuất; `(` → đẩy; `)` → pop đến `(`; toán tử → pop các toán tử có **độ ưu tiên ≥** (với `^` kết hợp **phải** thì chỉ pop khi **>**) rồi đẩy vào.

```cpp
#include <iostream>
#include <stack>
#include <string>
using namespace std;

int uutien(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    if (c == '^') return 3;
    return 0;
}
string hauTo(const string &s) {
    string out; stack<char> st;
    for (char c : s) {
        if (c == ' ') continue;
        if (isalnum(c)) out += c;
        else if (c == '(') st.push(c);
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') { out += st.top(); st.pop(); }
            st.pop();                                // bỏ '('
        } else {
            while (!st.empty() && st.top() != '(' &&
                   (uutien(st.top()) > uutien(c) || (uutien(st.top()) == uutien(c) && c != '^')))
                { out += st.top(); st.pop(); }
            st.push(c);
        }
    }
    while (!st.empty()) { out += st.top(); st.pop(); }
    return out;
}
int main() {
    cout << hauTo("(2+3)*4-6/2") << endl;            // 23+4*62/-
    cout << hauTo("a+b*c^d") << endl;                // abcd^*+
    cout << hauTo("a^b^c") << endl;                  // abc^^ (^ kết hợp phải)
    return 0;
}
```

## Dạng 3.3: Tính giá trị biểu thức hậu tố và tiền tố (token nhiều chữ số)

- **Hậu tố**: toán hạng → push; toán tử → pop `b` rồi `a`, push `a op b`.
- **Tiền tố**: duyệt **từ phải sang trái**; pop `a` (toán hạng trái) rồi `b`, push `a op b`.

```cpp
#include <iostream>
#include <stack>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

long long ap(char op, long long a, long long b) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        default:  return a / b;
    }
}
bool laSo(const string &t) { return isdigit(t[0]) || (t.size() > 1 && t[0] == '-'); }

long long hauToTinh(const string &s) {
    stack<long long> st; istringstream in(s); string t;
    while (in >> t) {
        if (laSo(t)) st.push(stoll(t));
        else {
            long long b = st.top(); st.pop();
            long long a = st.top(); st.pop();
            st.push(ap(t[0], a, b));
        }
    }
    return st.top();
}
long long tienToTinh(const string &s) {
    vector<string> v; istringstream in(s); string t;
    while (in >> t) v.push_back(t);
    stack<long long> st;
    for (int i = (int)v.size() - 1; i >= 0; i--) {
        if (laSo(v[i])) st.push(stoll(v[i]));
        else {
            long long a = st.top(); st.pop();        // toán hạng TRÁI
            long long b = st.top(); st.pop();
            st.push(ap(v[i][0], a, b));
        }
    }
    return st.top();
}
int main() {
    cout << hauToTinh("5 1 2 + 4 * + 3 -") << endl;  // 14
    cout << tienToTinh("+ 9 * 2 3") << endl;         // 15
    cout << tienToTinh("- + 7 * 4 5 + 2 0") << endl; // 25
    return 0;
}
```

## Dạng 3.4: Máy tính cơ bản (`+ − × ÷`, ngoặc, số âm) – hai stack

Ngăn xếp **toán hạng** và ngăn xếp **toán tử**; áp dụng toán tử có độ ưu tiên cao hơn trước. Xử lý dấu âm đơn ngôi bằng cách thêm `0` phía trước.

```cpp
#include <iostream>
#include <stack>
#include <string>
using namespace std;

int uutien(char c) { return (c == '+' || c == '-') ? 1 : (c == '*' || c == '/') ? 2 : 0; }
void apDung(stack<long long> &v, char op) {
    long long b = v.top(); v.pop();
    long long a = v.top(); v.pop();
    v.push(op == '+' ? a + b : op == '-' ? a - b : op == '*' ? a * b : a / b);
}
long long tinh(const string &s) {
    stack<long long> v; stack<char> o;
    bool canSo = true;                               // đang chờ một toán hạng?
    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (c == ' ') continue;
        if (isdigit(c)) {
            long long x = 0;
            while (i < (int)s.size() && isdigit(s[i])) x = x * 10 + (s[i++] - '0');
            i--; v.push(x); canSo = false;
        } else if (c == '(') { o.push(c); canSo = true; }
        else if (c == ')') {
            while (o.top() != '(') { apDung(v, o.top()); o.pop(); }
            o.pop(); canSo = false;
        } else {
            if (canSo && (c == '-' || c == '+')) v.push(0);            // dấu đơn ngôi
            while (!o.empty() && o.top() != '(' && uutien(o.top()) >= uutien(c)) { apDung(v, o.top()); o.pop(); }
            o.push(c); canSo = true;
        }
    }
    while (!o.empty()) { apDung(v, o.top()); o.pop(); }
    return v.top();
}
int main() {
    cout << tinh("3+2*2") << endl;                   // 7
    cout << tinh("2*(5+5*2)/3+(6/2+8)") << endl;     // 21
    cout << tinh("(1+(4+5+2)-3)+(6+8)") << endl;     // 23
    cout << tinh("-(2+3)*2") << endl;                // -10
    return 0;
}
```

## Dạng 3.5: Phần tử lớn hơn kế tiếp (Next Greater Element) – stack đơn điệu giảm

Duyệt **từ phải sang trái**; pop mọi phần tử `≤` hiện tại; đỉnh còn lại (nếu có) là đáp án. Mỗi phần tử vào/ra **một lần** → O(n). Mảng **vòng**: duyệt `2n − 1 … 0` với chỉ số `i % n`.

```cpp
#include <iostream>
#include <stack>
#include <vector>
using namespace std;

vector<int> nextGreater(const vector<int> &a, bool vong) {
    int n = a.size(), lap = vong ? 2 * n : n;
    vector<int> res(n, -1);
    stack<int> st;                                   // giá trị, giảm dần từ đáy → đỉnh
    for (int i = lap - 1; i >= 0; i--) {
        int x = a[i % n];
        while (!st.empty() && st.top() <= x) st.pop();
        if (i < n && !st.empty()) res[i] = st.top();
        st.push(x);
    }
    return res;
}
int main() {
    for (int x : nextGreater({4, 5, 2, 25}, false)) cout << x << " ";   // 5 25 25 -1
    cout << endl;
    for (int x : nextGreater({1, 2, 1}, true)) cout << x << " ";        // 2 -1 2
    cout << endl;
    return 0;
}
```
> Biến thể: *next smaller* (đổi chiều so sánh); *previous greater/smaller* (duyệt từ trái sang phải).

## Dạng 3.6: Nhiệt độ hằng ngày và khoảng giá (Stock Span)

- **Daily Temperatures**: số ngày phải chờ để có ngày ấm hơn → stack chỉ số, pop khi gặp giá trị **lớn hơn**.
- **Stock Span**: số ngày liên tiếp (tính cả hôm nay) có giá ≤ hôm nay → pop khi `≤`, `span = i − top`.

```cpp
#include <iostream>
#include <stack>
#include <vector>
using namespace std;

int main() {
    vector<int> t = {73, 74, 75, 71, 69, 72, 76, 73};
    int n = t.size();
    vector<int> cho(n, 0);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && t[st.top()] < t[i]) { cho[st.top()] = i - st.top(); st.pop(); }
        st.push(i);
    }
    for (int x : cho) cout << x << " ";              // 1 1 4 2 1 1 0 0
    cout << endl;

    vector<int> p = {100, 80, 60, 70, 60, 75, 85};
    stack<int> s2;
    for (int i = 0; i < (int)p.size(); i++) {
        while (!s2.empty() && p[s2.top()] <= p[i]) s2.pop();
        cout << (s2.empty() ? i + 1 : i - s2.top()) << " ";     // 1 1 1 2 1 4 6
        s2.push(i);
    }
    cout << endl;
    return 0;
}
```

## Dạng 3.7: Hình chữ nhật lớn nhất trong biểu đồ cột và trong ma trận nhị phân

- **Histogram**: stack chỉ số có chiều cao **tăng dần**; khi gặp cột thấp hơn thì pop và tính diện tích với cột vừa pop làm chiều cao.
- **Ma trận 0/1**: với mỗi hàng, tính mảng chiều cao liên tiếp số 1 rồi áp dụng histogram. O(R·C).

```cpp
#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;

long long histogram(vector<int> h) {
    h.push_back(0);                                  // lính canh
    stack<int> st; long long best = 0;
    for (int i = 0; i < (int)h.size(); i++) {
        while (!st.empty() && h[st.top()] >= h[i]) {
            int cao = h[st.top()]; st.pop();
            int rong = st.empty() ? i : i - st.top() - 1;
            best = max(best, (long long)cao * rong);
        }
        st.push(i);
    }
    return best;
}
int main() {
    cout << histogram({2, 1, 5, 6, 2, 3}) << endl;   // 10

    int a[4][5] = {{1,0,1,0,0},{1,0,1,1,1},{1,1,1,1,1},{1,0,0,1,0}};
    vector<int> h(5, 0); long long best = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 5; j++) h[j] = a[i][j] ? h[j] + 1 : 0;
        best = max(best, histogram(h));
    }
    cout << best << endl;                            // 6
    return 0;
}
```

## Dạng 3.8: Hứng nước mưa (Trapping Rain Water)

Mỗi khi gặp cột **cao hơn đỉnh stack** thì có một "chỗ trũng": nước = `(min(cột trái, cột phải) − đáy) × bề rộng`.

```cpp
#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<int> h = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};
    stack<int> st; int nuoc = 0;
    for (int i = 0; i < (int)h.size(); i++) {
        while (!st.empty() && h[i] > h[st.top()]) {
            int day = h[st.top()]; st.pop();
            if (st.empty()) break;
            int rong = i - st.top() - 1;
            nuoc += (min(h[i], h[st.top()]) - day) * rong;
        }
        st.push(i);
    }
    cout << nuoc << endl;                            // 6
    return 0;
}
```

## Dạng 3.9: Xoá các ký tự trùng kề nhau (và nhóm K ký tự trùng)

Stack lưu `(ký tự, số lần liên tiếp)`; khi đếm đạt `K` thì xoá cả nhóm.

```cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

string xoaTrung(const string &s, int k) {
    vector<pair<char,int>> st;
    for (char c : s) {
        if (!st.empty() && st.back().first == c) {
            if (++st.back().second == k) st.pop_back();
        } else st.push_back({c, 1});
    }
    string kq;
    for (auto &p : st) kq += string(p.second, p.first);
    return kq;
}
int main() {
    cout << xoaTrung("abbaca", 2) << endl;           // ca
    cout << xoaTrung("deeedbbcccbdaa", 3) << endl;   // aa
    return 0;
}
```

## Dạng 3.10: Giải mã xâu lồng nhau `k[...]` (Decode String)

Hai stack: số lần lặp và xâu đang xây dở. Gặp `[` → lưu trạng thái; gặp `]` → lặp xâu hiện tại rồi nối vào xâu trước.

```cpp
#include <iostream>
#include <stack>
#include <string>
using namespace std;

string giaiMa(const string &s) {
    stack<string> ss; stack<int> sk;
    string cur; int k = 0;
    for (char c : s) {
        if (isdigit(c)) k = k * 10 + (c - '0');
        else if (c == '[') { sk.push(k); ss.push(cur); k = 0; cur = ""; }
        else if (c == ']') {
            int lan = sk.top(); sk.pop();
            string t = ss.top(); ss.pop();
            for (int i = 0; i < lan; i++) t += cur;
            cur = t;
        } else cur += c;
    }
    return cur;
}
int main() {
    cout << giaiMa("3[a2[c]]") << endl;              // accaccacc
    cout << giaiMa("2[ab]3[c]") << endl;             // ababccc
    return 0;
}
```

## Dạng 3.11: Rút gọn đường dẫn (Simplify Path)

Tách theo `/`; `.` và rỗng → bỏ qua; `..` → pop; còn lại → push.

```cpp
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

string rutGon(const string &path) {
    vector<string> st; string t;
    istringstream in(path);
    while (getline(in, t, '/')) {
        if (t.empty() || t == ".") continue;
        if (t == "..") { if (!st.empty()) st.pop_back(); }
        else st.push_back(t);
    }
    string kq;
    for (auto &x : st) kq += "/" + x;
    return kq.empty() ? "/" : kq;
}
int main() {
    cout << rutGon("/a/./b/../../c/") << endl;       // /c
    cout << rutGon("/home//foo/") << endl;           // /home/foo
    cout << rutGon("/../") << endl;                  // /
    return 0;
}
```

## Dạng 3.12: Va chạm thiên thạch (Asteroid Collision)

Số dương đi phải, số âm đi trái; chỉ va chạm khi **đỉnh dương, phần tử mới âm**.

```cpp
#include <iostream>
#include <vector>
using namespace std;

vector<int> vaCham(const vector<int> &a) {
    vector<int> st;
    for (int x : a) {
        bool con = true;
        while (con && x < 0 && !st.empty() && st.back() > 0) {
            if (st.back() < -x) st.pop_back();               // thiên thạch trên stack nhỏ hơn → nổ
            else { if (st.back() == -x) st.pop_back(); con = false; }
        }
        if (con) st.push_back(x);
    }
    return st;
}
int main() {
    for (int x : vaCham({5, 10, -5})) cout << x << " ";
    cout << endl;                                    // 5 10
    for (int x : vaCham({8, -8})) cout << x << " ";
    cout << "(rong)" << endl;                        // (rong)
    for (int x : vaCham({10, 2, -5})) cout << x << " ";
    cout << endl;                                    // 10
    return 0;
}
```

## Dạng 3.13: Tổng các giá trị nhỏ nhất của mọi mảng con (Sum of Subarray Minimums)

Với mỗi `a[i]`: `L[i]` = số vị trí kéo dài sang trái (tới phần tử **nhỏ hơn hẳn** gần nhất), `R[i]` = sang phải (tới phần tử **nhỏ hơn hoặc bằng** gần nhất); đóng góp `a[i] · L[i] · R[i]`. Lệch `<` / `≤` ở hai phía để không đếm trùng khi có giá trị bằng nhau.

```cpp
#include <iostream>
#include <stack>
#include <vector>
using namespace std;

int main() {
    vector<int> a = {3, 1, 2, 4};
    int n = a.size();
    vector<int> L(n), R(n);
    stack<int> st;
    for (int i = 0; i < n; i++) {                    // phần tử nhỏ hơn hẳn gần nhất bên trái
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        L[i] = st.empty() ? i + 1 : i - st.top();
        st.push(i);
    }
    while (!st.empty()) st.pop();
    for (int i = n - 1; i >= 0; i--) {               // phần tử nhỏ hơn hoặc bằng gần nhất bên phải
        while (!st.empty() && a[st.top()] > a[i]) st.pop();
        R[i] = st.empty() ? n - i : st.top() - i;
        st.push(i);
    }
    long long tong = 0;
    for (int i = 0; i < n; i++) tong += (long long)a[i] * L[i] * R[i];
    cout << tong << endl;                            // 17
    return 0;
}
```

## Dạng 3.14: Khử đệ quy bằng ngăn xếp tường minh (Quick Sort không đệ quy)

Mỗi lời gọi đệ quy `(l, r)` → một phần tử trong stack. Tránh tràn stack hệ thống khi độ sâu lớn.

```cpp
#include <iostream>
#include <stack>
#include <utility>
#include <algorithm>
using namespace std;

int phanHoach(int a[], int l, int r) {               // Lomuto
    int p = a[r], i = l - 1;
    for (int j = l; j < r; j++) if (a[j] <= p) swap(a[++i], a[j]);
    swap(a[i + 1], a[r]);
    return i + 1;
}
void quickSort(int a[], int n) {
    stack<pair<int,int>> st;
    st.push({0, n - 1});
    while (!st.empty()) {
        auto [l, r] = st.top(); st.pop();
        if (l >= r) continue;
        int m = phanHoach(a, l, r);
        st.push({l, m - 1});
        st.push({m + 1, r});
    }
}
int main() {
    int a[] = {10, 7, 8, 9, 1, 5}, n = 6;
    quickSort(a, n);
    for (int x : a) cout << x << " ";                // 1 5 7 8 9 10
    cout << endl;
    return 0;
}
```
> Cùng cách này khử đệ quy DFS (xem tài liệu đồ thị), duyệt cây không đệ quy (xem tài liệu cây).

## Dạng 3.15: Undo / Redo (hai ngăn xếp)

Mỗi thao tác mới: đẩy trạng thái cũ vào `undo`, **xoá sạch `redo`**. Undo: lấy từ `undo`, đẩy trạng thái hiện tại vào `redo`.

```cpp
#include <iostream>
#include <stack>
#include <string>
using namespace std;

struct Editor {
    string text;
    stack<string> undoS, redoS;
    void type(const string &s) { undoS.push(text); text += s; while (!redoS.empty()) redoS.pop(); }
    void undo() { if (undoS.empty()) return; redoS.push(text); text = undoS.top(); undoS.pop(); }
    void redo() { if (redoS.empty()) return; undoS.push(text); text = redoS.top(); redoS.pop(); }
};
int main() {
    Editor e;
    e.type("a"); e.type("b"); e.type("c");
    cout << e.text << " ";                           // abc
    e.undo(); e.undo(); cout << e.text << " ";       // a
    e.redo(); cout << e.text << " ";                 // ab
    e.type("x"); e.redo();                           // gõ mới → xoá redo, redo không còn tác dụng
    cout << e.text << endl;                          // abx
    return 0;
}
```

---

# 4. HÀNG ĐỢI: CÁC CÁCH CÀI ĐẶT

## Dạng 4.1: Hàng đợi bằng mảng tuyến tính và **nhược điểm** (không tái sử dụng chỗ trống)

```cpp
#include <iostream>
using namespace std;

const int MAXN = 5;
int q[MAXN], f = 0, r = 0;                           // [f, r) là các phần tử

bool push(int x) { if (r == MAXN) return false; q[r++] = x; return true; }
int pop() { return q[f++]; }

int main() {
    for (int i = 1; i <= 5; i++) push(i);
    pop(); pop();                                    // còn 3 phần tử, 2 chỗ trống ở đầu mảng
    cout << push(6) << endl;                         // 0: "đầy" dù thực tế còn chỗ → dùng hàng đợi vòng
    return 0;
}
```

## Dạng 4.2: Hàng đợi vòng (Circular Queue)

Chỉ số quay vòng bằng `% MAXN`; **biến `sz`** phân biệt đầy/rỗng (nếu chỉ dùng `front`, `rear` thì hai trạng thái trùng nhau).

```cpp
#include <iostream>
using namespace std;

const int MAXN = 5;
int q[MAXN], f = 0, r = 0, sz = 0;

bool push(int x) {
    if (sz == MAXN) return false;
    q[r] = x; r = (r + 1) % MAXN; sz++;
    return true;
}
bool pop(int &x) {
    if (sz == 0) return false;
    x = q[f]; f = (f + 1) % MAXN; sz--;
    return true;
}
int main() {
    for (int i = 1; i <= 5; i++) push(i);
    int x; pop(x); pop(x);
    cout << push(6) << push(7) << push(8) << endl;   // 110 (chỉ còn 2 chỗ)
    while (pop(x)) cout << x << " ";                 // 3 4 5 6 7
    cout << endl;
    return 0;
}
```

## Dạng 4.3: Hàng đợi bằng danh sách liên kết (con trỏ `head`, `tail`)

Thêm ở **cuối** (`tail`), lấy ở **đầu** (`head`) – cả hai O(1).

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *next; };
Node *head = NULL, *tail = NULL;

void push(int x) {
    Node *p = new Node{x, NULL};
    if (tail) tail->next = p; else head = p;
    tail = p;
}
bool pop(int &x) {
    if (!head) return false;
    Node *p = head; x = p->data; head = p->next;
    if (!head) tail = NULL;                          // quên dòng này → tail trỏ vùng đã xoá
    delete p;
    return true;
}
int main() {
    for (int i = 1; i <= 4; i++) push(i * 10);
    int x;
    while (pop(x)) cout << x << " ";                 // 10 20 30 40
    cout << endl;
    return 0;
}
```

## Dạng 4.4: Hàng đợi bằng hai ngăn xếp – `pop` O(1) *amortized*

`in` nhận phần tử mới; khi `out` rỗng mới **đổ cả `in` sang `out`** (đảo thứ tự). Mỗi phần tử bị di chuyển tối đa 2 lần ⇒ trung bình O(1).

```cpp
#include <iostream>
#include <stack>
using namespace std;

struct QueueBang2Stack {
    stack<int> in, out;
    void push(int x) { in.push(x); }
    void dichChuyen() { if (out.empty()) while (!in.empty()) { out.push(in.top()); in.pop(); } }
    int pop() { dichChuyen(); int x = out.top(); out.pop(); return x; }
    int front() { dichChuyen(); return out.top(); }
    bool empty() { return in.empty() && out.empty(); }
};
int main() {
    QueueBang2Stack q;
    q.push(1); q.push(2); q.push(3);
    cout << q.pop() << " ";                          // 1
    q.push(4);
    while (!q.empty()) cout << q.pop() << " ";       // 2 3 4
    cout << endl;
    return 0;
}
```

## Dạng 4.5: Ngăn xếp bằng hai hàng đợi và bằng một hàng đợi

- **Hai hàng đợi**: `push` O(1) vào `q1`; `pop`: chuyển `n−1` phần tử sang `q2`, phần tử cuối là kết quả, rồi **hoán đổi vai trò**.
- **Một hàng đợi**: sau mỗi `push`, xoay `n−1` phần tử đầu ra cuối ⇒ phần tử mới nằm ở đầu hàng (`push` O(n), `pop` O(1)).

```cpp
#include <iostream>
#include <queue>
using namespace std;

struct Stack2Q {
    queue<int> q1, q2;
    void push(int x) { q1.push(x); }
    int pop() {
        while (q1.size() > 1) { q2.push(q1.front()); q1.pop(); }
        int x = q1.front(); q1.pop();
        swap(q1, q2);
        return x;
    }
    int top() { int x = pop(); push(x); return x; }
};
struct Stack1Q {
    queue<int> q;
    void push(int x) {
        q.push(x);
        for (size_t i = 1; i < q.size(); i++) { q.push(q.front()); q.pop(); }
    }
    int pop() { int x = q.front(); q.pop(); return x; }
    int top() { return q.front(); }
};
int main() {
    Stack2Q a;
    a.push(1); a.push(2); a.push(3);
    cout << a.pop() << a.top();                      // 32
    a.push(4);
    cout << a.pop() << a.pop() << a.pop() << endl;   // 421
    Stack1Q b;
    b.push(1); b.push(2); b.push(3);
    cout << b.pop() << b.pop() << b.pop() << endl;   // 321
    return 0;
}
```

---

# 5. HÀNG ĐỢI: CÁC DẠNG BÀI KINH ĐIỂN

## Dạng 5.1: BFS (duyệt theo tầng, đường ngắn nhất không trọng số)

Dạng ứng dụng quan trọng nhất của hàng đợi. Mẫu chung: đẩy nguồn vào queue, **đánh dấu ngay khi đẩy**, lấy ra → mở rộng láng giềng. O(V + E). Xem chi tiết (đồ thị, lưới, BFS 0–1, đa nguồn) trong tài liệu đồ thị; duyệt theo mức của cây trong tài liệu cây. Mẫu rút gọn:

```cpp
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    int n = 6;
    vector<int> ke[7];
    int e[][2] = {{1,2},{1,3},{2,4},{3,4},{4,5},{5,6}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); ke[c[1]].push_back(c[0]); }
    vector<int> d(n + 1, -1);
    queue<int> q; q.push(1); d[1] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : ke[u]) if (d[v] == -1) { d[v] = d[u] + 1; q.push(v); }
    }
    cout << d[6] << endl;                            // 4
    return 0;
}
```

## Dạng 5.2: Sinh các số nhị phân từ 1 đến n

Từ xâu `s` sinh ra `s+"0"` và `s+"1"`; hàng đợi giữ **đúng thứ tự tăng dần**.

```cpp
#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {
    int n = 5;
    queue<string> q; q.push("1");
    for (int i = 1; i <= n; i++) {
        string s = q.front(); q.pop();
        cout << s << " ";                            // 1 10 11 100 101
        q.push(s + "0"); q.push(s + "1");
    }
    cout << endl;
    return 0;
}
```

## Dạng 5.3: Bài toán Josephus (vòng tròn loại người thứ k)

Chuyển `k − 1` người từ đầu xuống cuối, người thứ `k` bị loại.

```cpp
#include <iostream>
#include <queue>
using namespace std;

int main() {
    int n = 7, k = 3;
    queue<int> q;
    for (int i = 1; i <= n; i++) q.push(i);
    while (q.size() > 1) {
        for (int i = 1; i < k; i++) { q.push(q.front()); q.pop(); }
        cout << q.front() << " ";                    // thứ tự bị loại: 3 6 2 7 5 1
        q.pop();
    }
    cout << "-> " << q.front() << endl;              // -> 4
    return 0;
}
```
> Với `n` lớn dùng công thức truy hồi `J(1) = 0`, `J(i) = (J(i−1) + k) mod i` – O(n).

## Dạng 5.4: Giá trị lớn nhất / nhỏ nhất của cửa sổ trượt – deque đơn điệu, O(n)

Deque lưu **chỉ số**, giá trị **giảm dần** (cho max) hoặc **tăng dần** (cho min); đầu deque luôn là đáp án. Hai thao tác mỗi bước: bỏ chỉ số **ra khỏi cửa sổ** ở đầu; bỏ các phần tử **kém hơn** ở cuối.

```cpp
#include <iostream>
#include <deque>
#include <vector>
using namespace std;

int main() {
    vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    int n = a.size(), k = 3;
    deque<int> mx, mn;
    for (int i = 0; i < n; i++) {
        while (!mx.empty() && mx.front() <= i - k) mx.pop_front();
        while (!mx.empty() && a[mx.back()] <= a[i]) mx.pop_back();
        mx.push_back(i);
        while (!mn.empty() && mn.front() <= i - k) mn.pop_front();
        while (!mn.empty() && a[mn.back()] >= a[i]) mn.pop_back();
        mn.push_back(i);
        if (i >= k - 1) cout << a[mx.front()] << "/" << a[mn.front()] << " ";
    }
    cout << endl;                                    // 3/-1 3/-3 5/-3 5/-3 6/3 7/3
    return 0;
}
```

## Dạng 5.5: Mảng con ngắn nhất có tổng ≥ K (cho phép số âm) – deque trên tổng tiền tố

`P[i]` = tổng tiền tố. Với mỗi `i`: (1) trong khi `P[i] − P[đầu deque] ≥ K` → cập nhật đáp án, bỏ đầu; (2) bỏ các cuối có `P ≥ P[i]` (vô ích vì `i` muộn hơn và nhỏ hơn); (3) đẩy `i`.

```cpp
#include <iostream>
#include <deque>
#include <vector>
#include <algorithm>
using namespace std;

int ngannhat(const vector<int> &a, long long K) {
    int n = a.size(), best = n + 1;
    vector<long long> P(n + 1, 0);
    for (int i = 0; i < n; i++) P[i + 1] = P[i] + a[i];
    deque<int> dq;
    for (int i = 0; i <= n; i++) {
        while (!dq.empty() && P[i] - P[dq.front()] >= K) { best = min(best, i - dq.front()); dq.pop_front(); }
        while (!dq.empty() && P[dq.back()] >= P[i]) dq.pop_back();
        dq.push_back(i);
    }
    return best == n + 1 ? -1 : best;
}
int main() {
    cout << ngannhat({2, -1, 2}, 3) << " ";          // 3
    cout << ngannhat({1, 2}, 4) << " ";              // -1
    cout << ngannhat({84, -37, 32, 40, 95}, 167) << endl;   // 3
    return 0;
}
```

## Dạng 5.6: Ký tự đầu tiên không lặp trong luồng dữ liệu

Hàng đợi giữ các ký tự **ứng viên** theo thứ tự xuất hiện; mảng đếm loại bỏ ứng viên bị lặp ở đầu hàng.

```cpp
#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {
    string s = "aabc";
    int dem[26] = {};
    queue<char> q;
    for (char c : s) {
        dem[c - 'a']++;
        q.push(c);
        while (!q.empty() && dem[q.front() - 'a'] > 1) q.pop();
        cout << (q.empty() ? '#' : q.front()) << " ";   // a # b b
    }
    cout << endl;
    return 0;
}
```

## Dạng 5.7: Lan truyền nhiều nguồn – cam thối (Rotting Oranges)

Đẩy **tất cả cam thối** vào hàng đợi từ đầu; mỗi "tầng" BFS = 1 phút.

```cpp
#include <iostream>
#include <queue>
using namespace std;

int main() {
    int g[3][3] = {{2,1,1},{1,1,0},{0,1,1}}, n = 3, m = 3, tuoi = 0, phut = 0;
    queue<pair<int,int>> q;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) { if (g[i][j] == 2) q.push({i, j}); if (g[i][j] == 1) tuoi++; }
    int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
    while (!q.empty() && tuoi > 0) {
        int sz = q.size();                           // một tầng = một phút
        while (sz--) {
            auto [x, y] = q.front(); q.pop();
            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k], ny = y + dy[k];
                if (nx >= 0 && ny >= 0 && nx < n && ny < m && g[nx][ny] == 1) {
                    g[nx][ny] = 2; tuoi--; q.push({nx, ny});
                }
            }
        }
        phut++;
    }
    cout << (tuoi ? -1 : phut) << endl;              // 4
    return 0;
}
```

## Dạng 5.8: Mô phỏng hàng đợi một quầy phục vụ (tính thời gian chờ)

Khách đến theo thứ tự; quầy phục vụ lần lượt: `bắt đầu = max(giờ đến, giờ quầy rảnh)`.

```cpp
#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

struct Khach { int den, phucVu; };

int main() {
    queue<Khach> q;
    for (Khach k : {Khach{0, 5}, Khach{1, 3}, Khach{2, 2}, Khach{8, 4}}) q.push(k);
    int quayRanh = 0, tongCho = 0, soKhach = q.size();
    while (!q.empty()) {
        Khach k = q.front(); q.pop();
        int batDau = max(k.den, quayRanh);
        tongCho += batDau - k.den;
        quayRanh = batDau + k.phucVu;
    }
    cout << tongCho << " " << (double)tongCho / soKhach << endl;    // 12 3
    return 0;
}
```

## Dạng 5.9: Trung bình trượt và đếm lời gọi gần đây (cửa sổ cố định bằng queue)

```cpp
#include <iostream>
#include <queue>
#include <iomanip>
using namespace std;

int main() {
    // (a) Trung bình của k số gần nhất
    int k = 3; queue<int> q; double tong = 0;
    for (int x : {1, 10, 3, 5}) {
        q.push(x); tong += x;
        if ((int)q.size() > k) { tong -= q.front(); q.pop(); }
        cout << fixed << setprecision(2) << tong / q.size() << " ";     // 1.00 5.50 4.67 6.00
    }
    cout << endl;

    // (b) Số lời gọi trong 3000 ms gần nhất
    queue<int> goi;
    for (int t : {1, 100, 3001, 3002}) {
        goi.push(t);
        while (goi.front() < t - 3000) goi.pop();
        cout << goi.size() << " ";                   // 1 2 3 3
    }
    cout << endl;
    return 0;
}
```

## Dạng 5.10: Mô phỏng chia vé và xếp bài (Time to Buy Tickets, Reveal Cards)

```cpp
#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    // (a) Mỗi lần mua 1 vé rồi ra cuối hàng nếu còn nhu cầu. Người ở vị trí k mất bao lâu?
    vector<int> v = {2, 3, 2}; int k = 2, t = 0;
    queue<pair<int,int>> q;                          // (vị trí, số vé cần)
    for (int i = 0; i < (int)v.size(); i++) q.push({i, v[i]});
    while (true) {
        auto [i, c] = q.front(); q.pop();
        t++;
        if (c - 1 == 0) { if (i == k) break; }
        else q.push({i, c - 1});
    }
    cout << t << endl;                               // 6

    // (b) Xếp bộ bài để lật lần lượt ra dãy tăng dần ("lật 1 lá, chuyển 1 lá xuống cuối")
    vector<int> bo = {17, 13, 11, 2, 3, 5, 7};
    sort(bo.begin(), bo.end());
    int n = bo.size();
    vector<int> kq(n);
    queue<int> vt;
    for (int i = 0; i < n; i++) vt.push(i);
    for (int x : bo) {
        kq[vt.front()] = x; vt.pop();
        if (!vt.empty()) { vt.push(vt.front()); vt.pop(); }
    }
    for (int x : kq) cout << x << " ";               // 2 13 3 11 5 17 7
    cout << endl;
    return 0;
}
```

---

# 6. HÀNG ĐỢI ƯU TIÊN

`priority_queue<T>` là **max-heap** mặc định; `priority_queue<T, vector<T>, greater<T>>` là **min-heap**. push/pop O(log n), top O(1). (Cài đặt heap chi tiết ở tài liệu cây nhị phân.)

## Dạng 6.1: Tuỳ biến thứ tự ưu tiên (struct, lambda, pair)

```cpp
#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

struct CongViec {
    int uuTien; string ten;
    bool operator<(const CongViec &o) const { return uuTien < o.uuTien; }   // lớn hơn = ưu tiên hơn
};
int main() {
    priority_queue<CongViec> pq;
    pq.push({2, "viet bao cao"}); pq.push({5, "sua loi"}); pq.push({1, "doc mail"});
    while (!pq.empty()) { cout << pq.top().ten << " | "; pq.pop(); }
    cout << endl;                                    // sua loi | viet bao cao | doc mail |

    auto cmp = [](pair<int,int> a, pair<int,int> b) { return a.second > b.second; };    // min theo second
    priority_queue<pair<int,int>, vector<pair<int,int>>, decltype(cmp)> pq2(cmp);
    pq2.push({1, 30}); pq2.push({2, 10}); pq2.push({3, 20});
    cout << pq2.top().first << endl;                 // 2
    return 0;
}
```
> Với `priority_queue`, comparator **đảo ngược** so với `sort`: "nhỏ hơn" nghĩa là *ưu tiên thấp hơn* và đứng sau.

## Dạng 6.2: Phần tử lớn thứ K – min-heap kích thước K

Giữ K phần tử lớn nhất; đỉnh min-heap là phần tử lớn thứ K. O(n log K).

```cpp
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    int a[] = {3, 2, 1, 5, 6, 4}, n = 6, k = 2;
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int i = 0; i < n; i++) { pq.push(a[i]); if ((int)pq.size() > k) pq.pop(); }
    cout << pq.top() << endl;                        // 5
    return 0;
}
```

## Dạng 6.3: Trộn K dãy đã sắp xếp

Heap giữ phần tử nhỏ nhất của mỗi dãy: `(giá trị, dãy, vị trí)`. O(N log K).

```cpp
#include <iostream>
#include <queue>
#include <vector>
#include <tuple>
using namespace std;

int main() {
    vector<vector<int>> ds = {{1, 4, 5}, {1, 3, 4}, {2, 6}};
    typedef tuple<int,int,int> T;
    priority_queue<T, vector<T>, greater<T>> pq;
    for (int i = 0; i < (int)ds.size(); i++) pq.push({ds[i][0], i, 0});
    while (!pq.empty()) {
        auto [v, i, j] = pq.top(); pq.pop();
        cout << v << " ";
        if (j + 1 < (int)ds[i].size()) pq.push({ds[i][j + 1], i, j + 1});
    }
    cout << endl;                                    // 1 1 2 3 4 4 5 6
    return 0;
}
```

## Dạng 6.4: K phần tử xuất hiện nhiều nhất (Top K Frequent)

Đếm bằng `map`, rồi min-heap kích thước K theo **tần suất**.

```cpp
#include <iostream>
#include <queue>
#include <map>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<int> a = {1, 1, 1, 2, 2, 3};
    int k = 2;
    map<int,int> dem;
    for (int x : a) dem[x]++;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;   // (tần suất, giá trị)
    for (auto &p : dem) { pq.push({p.second, p.first}); if ((int)pq.size() > k) pq.pop(); }
    vector<int> kq;
    while (!pq.empty()) { kq.push_back(pq.top().second); pq.pop(); }
    reverse(kq.begin(), kq.end());
    for (int x : kq) cout << x << " ";               // 1 2
    cout << endl;
    return 0;
}
```

## Dạng 6.5: Sắp lại xâu để không có hai ký tự kề nhau giống nhau (Reorganize String)

Luôn lấy hai ký tự **còn nhiều nhất** (khác nhau) ghép vào kết quả.

```cpp
#include <iostream>
#include <queue>
#include <string>
using namespace std;

string sapLai(const string &s) {
    int dem[26] = {};
    for (char c : s) dem[c - 'a']++;
    priority_queue<pair<int,char>> pq;
    for (int i = 0; i < 26; i++) if (dem[i]) pq.push({dem[i], 'a' + i});
    string kq;
    while (pq.size() >= 2) {
        auto a = pq.top(); pq.pop();
        auto b = pq.top(); pq.pop();
        kq += a.second; kq += b.second;
        if (--a.first > 0) pq.push(a);
        if (--b.first > 0) pq.push(b);
    }
    if (!pq.empty()) {
        if (pq.top().first > 1) return "";           // không thể
        kq += pq.top().second;
    }
    return kq;
}
int main() {
    cout << sapLai("aab") << endl;                   // aba
    cout << "[" << sapLai("aaab") << "]" << endl;    // [] (không thể)
    return 0;
}
```

---

# 7. NGĂN XẾP / HÀNG ĐỢI ĐƠN ĐIỆU – TỔNG KẾT

| Cấu trúc | Duy trì | Bài điển hình | Độ phức tạp |
|---|---|---|---|
| **Stack đơn điệu giảm** | giá trị giảm dần từ đáy lên đỉnh | next greater, daily temperatures, stock span | O(n) |
| **Stack đơn điệu tăng** | giá trị tăng dần | next smaller, histogram, tổng min mảng con | O(n) |
| **Deque đơn điệu** | cả hai đầu: bỏ phần tử ngoài cửa sổ ở đầu, phần tử kém hơn ở cuối | max/min cửa sổ trượt, mảng con ngắn nhất tổng ≥ K | O(n) |

**Mẫu stack đơn điệu** (tìm phần tử lớn hơn gần nhất bên phải, lưu chỉ số):

```
for (i = 0..n-1):
    while (!st.empty() && a[st.top()] < a[i]):      // a[i] là "lớn hơn kế tiếp" của st.top()
        kq[st.top()] = i; st.pop();
    st.push(i);
```

**Cách nghĩ**: mỗi phần tử bị **đẩy vào một lần và lấy ra tối đa một lần** ⇒ tổng O(n) dù có vòng `while` lồng trong vòng `for`.

---

# 8. BẢNG NHẬN DẠNG ĐỀ BÀI

| Dấu hiệu trong đề | Cấu trúc / kỹ thuật | Mục |
|---|---|---|
| Ngoặc, thẻ HTML, "đóng–mở khớp nhau" | Stack | 3.1 |
| Biểu thức: trung tố ↔ hậu tố, tính giá trị, máy tính | Stack (Shunting-yard) / hai stack | 3.2–3.4 |
| "Phần tử lớn/nhỏ hơn gần nhất bên trái/phải" | Stack đơn điệu | 3.5, 3.6 |
| "Hình chữ nhật lớn nhất", "nước hứng được" | Stack đơn điệu | 3.7, 3.8 |
| "Xoá liên tiếp các phần tử giống nhau / cặp triệt tiêu" | Stack | 3.9, 3.12 |
| Xâu lồng nhau, `k[...]`, đường dẫn thư mục | Stack | 3.10, 3.11 |
| Đệ quy sâu bị tràn, chuyển DFS/quick sort sang vòng lặp | Stack tường minh | 3.14 |
| Undo/Redo, lịch sử trang | Hai stack | 3.15 |
| "Theo thứ tự đến trước phục vụ trước", mô phỏng xếp hàng | Queue | 5.8, 5.10 |
| Đường đi ngắn nhất không trọng số, duyệt theo tầng | **BFS** (queue) | 5.1 |
| "Lan truyền đồng thời từ nhiều nguồn" | BFS đa nguồn | 5.7 |
| Vòng tròn loại người, "chuyển xuống cuối hàng" | Queue (hoặc công thức Josephus) | 5.3 |
| Cửa sổ trượt cố định (tổng, trung bình, đếm) | Queue | 5.9 |
| Max/min trong **mọi cửa sổ** kích thước k | **Deque đơn điệu** | 5.4 |
| Mảng con ngắn nhất/dài nhất với tổng thoả điều kiện (có số âm) | Deque trên tổng tiền tố | 5.5 |
| "K lớn nhất/nhỏ nhất", "lấy cái tốt nhất liên tục" | Priority queue | 6 |
| Trộn K dãy đã sắp, Dijkstra, Huffman, nối dây | Priority queue | 6.3 |
| Cài đặt `queue` bằng `stack` (hoặc ngược lại) | hai cấu trúc phối hợp | 4.4, 4.5 |

**Chọn nhanh**: *quay về trạng thái trước / lồng nhau / đối xứng* → **Stack**. *Công bằng, theo tầng, theo thời gian* → **Queue**. *Cửa sổ trượt cần max/min* → **Deque đơn điệu**. *Luôn chọn phần tử "tốt nhất" thay đổi theo thời gian* → **Priority queue**.

---

# 9. LỖI SINH VIÊN HAY MẮC

1. **`pop()`/`top()`/`front()` trên cấu trúc rỗng** → crash. Luôn kiểm tra `empty()` (đặc biệt trong điều kiện `while`: `!st.empty() && …` phải đặt kiểm tra rỗng **trước**).
2. **Nhầm `pop()` trả về giá trị**: với STL phải `int x = st.top(); st.pop();`.
3. **Hàng đợi mảng tuyến tính**: không tái sử dụng chỗ trống → "đầy giả"; dùng hàng đợi vòng `% MAXN`.
4. **Hàng đợi vòng**: dùng chỉ `front`, `rear` mà không có `sz` hoặc ô trống dự phòng → **không phân biệt đầy và rỗng**.
5. **Danh sách liên kết**: quên `tail = NULL` khi hàng đợi trở nên rỗng; quên `delete` nút sau khi `pop`; quên khởi tạo `next = NULL`.
6. **Ngoặc**: quên kiểm tra stack **rỗng khi gặp ngoặc đóng** (`")("`), và quên kiểm tra stack rỗng **ở cuối** (`"(("`).
7. **Shunting-yard**: so sánh độ ưu tiên sai (`>` thay `>=`) → sai kết hợp trái; quên rằng `^` kết hợp **phải**; quên pop hết toán tử khi kết thúc; pop qua `(`.
8. **Tính hậu tố/tiền tố**: đảo thứ tự hai toán hạng (`a - b` thành `b - a`, quan trọng với `-`, `/`); token nhiều chữ số/số âm bị tách sai.
9. **Stack đơn điệu**: lưu **giá trị** trong khi cần **chỉ số** (mất khả năng tính khoảng cách); nhầm `<` và `<=` khi có giá trị **bằng nhau** (đếm trùng hoặc bỏ sót, nhất là bài tổng min mảng con).
10. **Histogram**: quên **lính canh** (cột cao 0 ở cuối) → còn phần tử sót trên stack chưa tính.
11. **Deque đơn điệu**: quên bỏ chỉ số **đã ra khỏi cửa sổ** ở đầu; lưu giá trị thay vì chỉ số.
12. **BFS**: đánh dấu `daTham` khi **lấy ra** thay vì khi **đẩy vào** → một đỉnh vào hàng đợi nhiều lần; quên lấy `size()` trước vòng lặp khi xử lý theo **tầng**.
13. **Priority queue**: nhầm max-heap/min-heap (quên `greater<>`); comparator của `priority_queue` **ngược** với `sort`; so sánh không thoả strict weak ordering; sửa phần tử đang nằm trong heap (không hỗ trợ – phải xoá lười: thêm bản mới và bỏ qua bản cũ khi lấy ra).
14. **Queue bằng hai stack**: đổ `in` sang `out` **khi `out` còn phần tử** → sai thứ tự (chỉ đổ khi `out` rỗng).
15. **Đệ quy sâu** (10⁵–10⁶ mức) gây tràn stack hệ thống → chuyển sang **stack tường minh**.
16. **Dùng `vector`/`string` làm stack** là hợp lệ và nhanh, nhưng nhớ `pop_back()` / `back()`; không dùng `erase(begin())` làm `pop` của queue (O(n)).

---

## Tài liệu tham khảo

- Nguyễn Duy Phương, Nguyễn Mạnh Sơn. *Bài giảng Cấu trúc dữ liệu và giải thuật*, Chương 4 (Ngăn xếp, hàng đợi, danh sách liên kết). Học viện Công nghệ Bưu chính Viễn thông, 2020.
- Cormen, Leiserson, Rivest, Stein. *Introduction to Algorithms*, chương Elementary Data Structures.
- Sedgewick, Wayne. *Algorithms*, chương Fundamentals (Stacks and Queues).
