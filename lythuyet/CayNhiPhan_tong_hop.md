# TỔNG HỢP CÁC DẠNG BÀI CÂY NHỊ PHÂN (BINARY TREE) – C++

> Mỗi dạng gồm: **nhận dạng → ý tưởng → độ phức tạp → code mẫu C++ hoàn chỉnh**.
> Code viết theo phong cách C-style, mỗi đoạn là một chương trình độc lập, đã biên dịch thử với `g++ -std=c++17`.
> Trong tài liệu, **độ cao của cây** tính theo **số nút** trên đường đi dài nhất từ gốc đến lá (cây rỗng có độ cao 0), trừ khi ghi chú khác.

## Mục lục

1. [Khái niệm, tính chất, biểu diễn](#1-khái-niệm-tính-chất-biểu-diễn)
2. [Các phép duyệt cây](#2-các-phép-duyệt-cây)
3. [Duyệt theo mức và các "góc nhìn" của cây](#3-duyệt-theo-mức-và-các-góc-nhìn)
4. [Tính chất và truy vấn trên cây nhị phân](#4-tính-chất-và-truy-vấn)
5. [Dựng cây, lưu trữ và biến đổi cây](#5-dựng-cây-lưu-trữ-và-biến-đổi)
6. [Cây nhị phân tìm kiếm (BST)](#6-cây-nhị-phân-tìm-kiếm-bst)
7. [Cây AVL](#7-cây-avl)
8. [Heap – cây nhị phân hoàn chỉnh trong mảng](#8-heap--cây-nhị-phân-hoàn-chỉnh-trong-mảng)
9. [Cây biểu thức](#9-cây-biểu-thức)
10. [Bảng nhận dạng đề bài](#10-bảng-nhận-dạng-đề-bài)
11. [Lỗi sinh viên hay mắc](#11-lỗi-sinh-viên-hay-mắc)

---

# 1. KHÁI NIỆM, TÍNH CHẤT, BIỂU DIỄN

## 1.1 Định nghĩa và thuật ngữ

Cây nhị phân là cây mà **mỗi nút có tối đa hai con**: con trái và con phải (phân biệt thứ tự).

| Thuật ngữ | Ý nghĩa |
|---|---|
| Gốc, lá, nút trong | nút không có cha / nút không có con / nút có ít nhất một con |
| Mức (độ sâu) của nút | khoảng cách từ gốc (gốc ở mức 0) |
| Độ cao của cây | số mức (hoặc số nút trên đường dài nhất – tuỳ quy ước) |
| Cây nhị phân **đầy** (full) | mỗi nút có 0 hoặc 2 con |
| Cây nhị phân **hoàn chỉnh** (complete) | mọi mức đầy, trừ mức cuối; mức cuối dồn trái |
| Cây nhị phân **hoàn hảo** (perfect) | mọi nút trong có 2 con và mọi lá cùng mức |
| Cây **cân bằng** | với mọi nút, độ cao hai cây con chênh nhau ≤ 1 |
| Cây **suy biến** | mỗi nút một con (thành danh sách liên kết) |

## 1.2 Tính chất cần nhớ

- Mức `i` có **tối đa `2^i`** nút; cây độ cao `h` (đếm nút) có tối đa **`2^h − 1`** nút.
- Cây có `n` nút thì có `n − 1` cạnh; độ cao tối thiểu là `⌈log₂(n + 1)⌉`, tối đa là `n`.
- **Số lá = số nút có đúng 2 con + 1.**
- Số cây nhị phân khác nhau có `n` nút = **số Catalan** `C(n) = C(2n, n) / (n + 1)`.
- Duyệt trung thứ tự (LNR) của **BST** cho dãy **tăng dần**.
- Biết **LNR + (NLR hoặc LRN)** → dựng lại duy nhất cây (nếu giá trị đôi một khác nhau). NLR + LRN thì **không** đủ.

## 1.3 Biểu diễn

| Cách | Cấu trúc | Ưu | Nhược |
|---|---|---|---|
| **Liên kết** | `struct Node { int data; Node *left, *right; }` | linh hoạt, mọi hình dạng | tốn con trỏ, truy cập tuần tự |
| **Mảng** (cây hoàn chỉnh) | nút `i`: cha `(i−1)/2`, con trái `2i+1`, con phải `2i+2` (0-based) | gọn, truy cập O(1), cache tốt | lãng phí nếu cây không hoàn chỉnh |

### Mẫu chung: nút, dựng cây từ dãy mức (`-1` = rỗng), ba phép duyệt

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Node { int data; Node *left, *right; };

Node *build(const vector<int> &a) {                      // dãy theo mức, -1 là nút rỗng
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r);
    size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); }
        i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); }
        i++;
    }
    return r;
}
void NLR(Node *r) { if (r) { cout << r->data << " "; NLR(r->left); NLR(r->right); } }
void LNR(Node *r) { if (r) { LNR(r->left); cout << r->data << " "; LNR(r->right); } }
void LRN(Node *r) { if (r) { LRN(r->left); LRN(r->right); cout << r->data << " "; } }

int main() {
    /*        1
               / \
              2   3
             / \   \
            4   5   6    */
    Node *r = build({1, 2, 3, 4, 5, -1, 6});
    NLR(r); cout << endl;                               // 1 2 4 5 3 6
    LNR(r); cout << endl;                               // 4 2 5 1 3 6
    LRN(r); cout << endl;                               // 4 5 2 6 3 1
    return 0;
}
```
> Cây mẫu `{1,2,3,4,5,-1,6}` ở trên được dùng xuyên suốt tài liệu để dễ đối chiếu kết quả.

### Biểu diễn bằng mảng (cây hoàn chỉnh)

```cpp
#include <iostream>
#include <cmath>
using namespace std;

int a[] = {1, 2, 3, 4, 5, 6, 7}, n = 7;

void NLR(int i) { if (i < n) { cout << a[i] << " "; NLR(2*i+1); NLR(2*i+2); } }
void LNR(int i) { if (i < n) { LNR(2*i+1); cout << a[i] << " "; LNR(2*i+2); } }
void LRN(int i) { if (i < n) { LRN(2*i+1); LRN(2*i+2); cout << a[i] << " "; } }

int main() {
    NLR(0); cout << endl;                               // 1 2 4 5 3 6 7
    LNR(0); cout << endl;                               // 4 2 5 1 6 3 7
    LRN(0); cout << endl;                               // 4 5 2 6 7 3 1
    int i = 5;
    cout << "cha: " << (i - 1) / 2 << ", muc: " << (int)log2(i + 1) << endl;   // cha: 2, muc: 2
    return 0;
}
```

---

# 2. CÁC PHÉP DUYỆT CÂY

| Phép duyệt | Thứ tự | Ứng dụng điển hình |
|---|---|---|
| **NLR** (tiền thứ tự) | nút → trái → phải | sao chép cây, tuần tự hoá, biểu thức tiền tố |
| **LNR** (trung thứ tự) | trái → nút → phải | BST cho dãy tăng, biểu thức trung tố |
| **LRN** (hậu thứ tự) | trái → phải → nút | xoá cây, tính giá trị từ dưới lên, biểu thức hậu tố |
| **Theo mức** (BFS) | từng tầng | khoảng cách tới gốc, chiều rộng, các góc nhìn |

Độ phức tạp: **O(n)** thời gian, bộ nhớ O(h) (đệ quy/stack) hoặc O(1) (Morris).

## Dạng 2.1: Duyệt không đệ quy bằng stack (NLR, LNR, LRN)

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
void NLR(Node *r) {
    if (!r) return;
    stack<Node *> st; st.push(r);
    while (!st.empty()) {
        Node *p = st.top(); st.pop();
        cout << p->data << " ";
        if (p->right) st.push(p->right);                 // đẩy phải trước để trái được xử lý trước
        if (p->left) st.push(p->left);
    }
}
void LNR(Node *r) {
    stack<Node *> st; Node *p = r;
    while (p || !st.empty()) {
        while (p) { st.push(p); p = p->left; }
        p = st.top(); st.pop();
        cout << p->data << " ";
        p = p->right;
    }
}
void LRN(Node *r) {
    stack<Node *> st; Node *p = r, *last = NULL;
    while (p || !st.empty()) {
        while (p) { st.push(p); p = p->left; }
        Node *top = st.top();
        if (top->right && last != top->right) p = top->right;     // còn cây con phải chưa duyệt
        else { cout << top->data << " "; last = top; st.pop(); }
    }
}
int main() {
    Node *r = build({1, 2, 3, 4, 5, -1, 6});
    NLR(r); cout << endl;                               // 1 2 4 5 3 6
    LNR(r); cout << endl;                               // 4 2 5 1 3 6
    LRN(r); cout << endl;                               // 4 5 2 6 3 1
    return 0;
}
```

## Dạng 2.2: Duyệt trung thứ tự với bộ nhớ O(1) – Morris Traversal

Tạo **liên kết tạm** (threaded): nút phải nhất của cây con trái trỏ về nút hiện tại, dùng xong thì gỡ.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *left, *right; };

void morrisLNR(Node *r) {
    Node *cur = r;
    while (cur) {
        if (!cur->left) { cout << cur->data << " "; cur = cur->right; }
        else {
            Node *pre = cur->left;
            while (pre->right && pre->right != cur) pre = pre->right;
            if (!pre->right) { pre->right = cur; cur = cur->left; }          // tạo liên kết tạm
            else { pre->right = NULL; cout << cur->data << " "; cur = cur->right; }   // gỡ liên kết
        }
    }
}
int main() {
    Node n4{4, NULL, NULL}, n5{5, NULL, NULL}, n6{6, NULL, NULL};
    Node n2{2, &n4, &n5}, n3{3, NULL, &n6}, n1{1, &n2, &n3};
    morrisLNR(&n1);                                      // 4 2 5 1 3 6
    cout << endl;
    return 0;
}
```

---

# 3. DUYỆT THEO MỨC VÀ CÁC GÓC NHÌN

## Dạng 3.1: Duyệt theo mức (BFS) – in từng tầng, zigzag

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
int main() {
    Node *r = build({1, 2, 3, 4, 5, -1, 6});
    queue<Node *> q; q.push(r);
    bool daoChieu = false;
    int muc = 0, rongNhat = 0;
    while (!q.empty()) {
        int sz = q.size();                               // số nút của mức hiện tại
        rongNhat = max(rongNhat, sz);
        vector<int> v;
        for (int i = 0; i < sz; i++) {
            Node *p = q.front(); q.pop();
            v.push_back(p->data);
            if (p->left) q.push(p->left);
            if (p->right) q.push(p->right);
        }
        if (daoChieu) reverse(v.begin(), v.end());
        cout << "Muc " << muc++ << ":";
        for (int x : v) cout << " " << x;
        cout << endl;                                    // [1] [3 2] [4 5 6]
        daoChieu = !daoChieu;
    }
    cout << "Rong nhat: " << rongNhat << endl;           // 3
    return 0;
}
```

## Dạng 3.2: Góc nhìn trái, phải, trên, dưới và duyệt theo cột dọc

- **Góc nhìn phải/trái**: phần tử cuối/đầu của mỗi mức.
- **Góc nhìn trên/dưới và cột dọc**: gán **toạ độ ngang `hd`** (con trái `hd − 1`, con phải `hd + 1`) rồi BFS; `map<int, …>` giữ thứ tự theo `hd`.
  - *Nhìn trên*: lấy nút **đầu tiên** của mỗi `hd`; *nhìn dưới*: lấy nút **cuối cùng** gặp.

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <map>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
int main() {
    Node *r = build({1, 2, 3, 4, 5, -1, 6});
    vector<int> phai, trai;
    map<int, int> tren, duoi;
    map<int, vector<int>> doc;
    queue<pair<Node *, int>> q; q.push({r, 0});
    while (!q.empty()) {
        int sz = q.size();
        for (int i = 0; i < sz; i++) {
            auto [p, hd] = q.front(); q.pop();
            if (i == 0) trai.push_back(p->data);
            if (i == sz - 1) phai.push_back(p->data);
            if (!tren.count(hd)) tren[hd] = p->data;     // nút đầu tiên của cột
            duoi[hd] = p->data;                          // nút cuối cùng của cột
            doc[hd].push_back(p->data);
            if (p->left) q.push({p->left, hd - 1});
            if (p->right) q.push({p->right, hd + 1});
        }
    }
    cout << "Phai:"; for (int x : phai) cout << " " << x; cout << endl;                 // 1 3 6
    cout << "Trai:"; for (int x : trai) cout << " " << x; cout << endl;                 // 1 2 4
    cout << "Tren:"; for (auto &p : tren) cout << " " << p.second; cout << endl;        // 4 2 1 3 6
    cout << "Duoi:"; for (auto &p : duoi) cout << " " << p.second; cout << endl;        // 4 2 5 3 6
    for (auto &p : doc) { cout << "Cot " << p.first << ":"; for (int x : p.second) cout << " " << x; cout << endl; }
    return 0;
}
```

## Dạng 3.3: Duyệt đường biên (Boundary Traversal)

Biên = cạnh trái (không lá) + tất cả lá (trái → phải) + cạnh phải (không lá, theo chiều từ dưới lên).

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int data; Node *left, *right; };
bool la(Node *p) { return !p->left && !p->right; }

void canhTrai(Node *p, vector<int> &v) {
    while (p && !la(p)) { v.push_back(p->data); p = p->left ? p->left : p->right; }
}
void cacLa(Node *p, vector<int> &v) {
    if (!p) return;
    if (la(p)) { v.push_back(p->data); return; }
    cacLa(p->left, v); cacLa(p->right, v);
}
void canhPhai(Node *p, vector<int> &v) {
    vector<int> t;
    while (p && !la(p)) { t.push_back(p->data); p = p->right ? p->right : p->left; }
    for (int i = (int)t.size() - 1; i >= 0; i--) v.push_back(t[i]);
}
int main() {
    Node n4{4, NULL, NULL}, n5{5, NULL, NULL}, n6{6, NULL, NULL};
    Node n2{2, &n4, &n5}, n3{3, NULL, &n6}, n1{1, &n2, &n3};
    vector<int> v;
    v.push_back(n1.data);
    canhTrai(n1.left, v); cacLa(&n1, v); canhPhai(n1.right, v);
    for (int x : v) cout << x << " ";                    // 1 2 4 5 6 3
    cout << endl;
    return 0;
}
```

---

# 4. TÍNH CHẤT VÀ TRUY VẤN

## Dạng 4.1: Đếm nút, đếm lá, độ cao, tổng, max, độ sâu của nút

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
int demNut(Node *r)  { return r ? 1 + demNut(r->left) + demNut(r->right) : 0; }
int demLa(Node *r)   { if (!r) return 0; if (!r->left && !r->right) return 1; return demLa(r->left) + demLa(r->right); }
int cao(Node *r)     { return r ? 1 + max(cao(r->left), cao(r->right)) : 0; }
int tong(Node *r)    { return r ? r->data + tong(r->left) + tong(r->right) : 0; }
int lonNhat(Node *r) { return r ? max({r->data, lonNhat(r->left), lonNhat(r->right)}) : INT_MIN; }
int doSau(Node *r, int x, int muc = 0) {                 // mức của nút có giá trị x; -1 nếu không có
    if (!r) return -1;
    if (r->data == x) return muc;
    int t = doSau(r->left, x, muc + 1);
    return t != -1 ? t : doSau(r->right, x, muc + 1);
}
int main() {
    Node *r = build({1, 2, 3, 4, 5, -1, 6});
    cout << demNut(r) << " " << demLa(r) << " " << cao(r) << " "
         << tong(r) << " " << lonNhat(r) << " " << doSau(r, 6) << endl;   // 6 3 3 21 6 2
    return 0;
}
```

## Dạng 4.2: Cây cân bằng (O(n)), cây đầy, cây hoàn chỉnh, cây hoàn hảo

**Cân bằng O(n)**: hàm trả về độ cao, trả `-1` khi phát hiện mất cân bằng (tránh tính lại độ cao ở mỗi nút → O(n²)).
**Hoàn chỉnh**: duyệt theo mức, không được có nút thật sau khi đã gặp nút rỗng.

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <cstdlib>
#include <algorithm>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
int kiemTra(Node *r) {                                   // độ cao, hoặc -1 nếu mất cân bằng
    if (!r) return 0;
    int l = kiemTra(r->left); if (l == -1) return -1;
    int p = kiemTra(r->right); if (p == -1) return -1;
    return abs(l - p) > 1 ? -1 : 1 + max(l, p);
}
bool canBang(Node *r) { return kiemTra(r) != -1; }

bool daySu(Node *r) {                                    // full: 0 hoặc 2 con
    if (!r) return true;
    if (!r->left != !r->right) return false;
    return daySu(r->left) && daySu(r->right);
}
bool hoanChinh(Node *r) {
    queue<Node *> q; q.push(r);
    bool gapRong = false;
    while (!q.empty()) {
        Node *p = q.front(); q.pop();
        if (!p) { gapRong = true; continue; }
        if (gapRong) return false;
        q.push(p->left); q.push(p->right);
    }
    return true;
}
int main() {
    Node *a = build({1, 2, 3, 4, 5, -1, 6});
    Node *b = build({1, 2, 3, 4, 5, 6});
    Node *c = build({1, 2, -1, 3});                      // suy biến
    cout << canBang(a) << canBang(c) << endl;            // 10
    cout << hoanChinh(a) << hoanChinh(b) << endl;        // 01
    cout << daySu(a) << daySu(build({1, 2, 3})) << endl; // 01
    return 0;
}
```

## Dạng 4.3: Đường kính cây (đường đi dài nhất giữa hai nút)

Tại mỗi nút: `đường qua nút = (độ cao trái) + (độ cao phải)` (tính theo cạnh). Gộp trong một lần duyệt hậu thứ tự – O(n).

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
int duongKinh(Node *r, int &kq) {                        // trả về độ cao (số nút)
    if (!r) return 0;
    int l = duongKinh(r->left, kq), p = duongKinh(r->right, kq);
    kq = max(kq, l + p);                                 // số cạnh của đường đi qua r
    return 1 + max(l, p);
}
int main() {
    Node *r = build({1, 2, 3, 4, 5, -1, 6});
    int kq = 0; duongKinh(r, kq);
    cout << kq << endl;                                  // 4 cạnh (4-2-1-3-6)
    return 0;
}
```

## Dạng 4.4: Hai cây giống nhau, đối xứng, cây con, đảo cây (mirror)

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
bool giong(Node *a, Node *b) {
    if (!a || !b) return a == b;
    return a->data == b->data && giong(a->left, b->left) && giong(a->right, b->right);
}
bool guong(Node *a, Node *b) {                           // a là ảnh gương của b
    if (!a || !b) return a == b;
    return a->data == b->data && guong(a->left, b->right) && guong(a->right, b->left);
}
bool doiXung(Node *r) { return !r || guong(r->left, r->right); }
bool laCayCon(Node *r, Node *s) {                        // s có là cây con của r?
    if (!r) return !s;
    return giong(r, s) || laCayCon(r->left, s) || laCayCon(r->right, s);
}
void dao(Node *r) { if (r) { swap(r->left, r->right); dao(r->left); dao(r->right); } }
void LNR(Node *r) { if (r) { LNR(r->left); cout << r->data << " "; LNR(r->right); } }

int main() {
    Node *a = build({1, 2, 2, 3, 4, 4, 3});
    Node *t = build({1, 2, 3, 4, 5, -1, 6});
    cout << doiXung(a) << doiXung(t) << endl;            // 10
    cout << giong(t, build({1, 2, 3, 4, 5, -1, 6})) << endl;     // 1
    cout << laCayCon(t, build({2, 4, 5})) << endl;       // 1
    dao(t); LNR(t); cout << endl;                        // 6 3 1 5 2 4
    return 0;
}
```

## Dạng 4.5: Tổng đường đi (Path Sum): có tồn tại, liệt kê, đường đi bất kỳ lớn nhất

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
bool coDuongTong(Node *r, int s) {                       // từ gốc tới lá
    if (!r) return false;
    if (!r->left && !r->right) return s == r->data;
    return coDuongTong(r->left, s - r->data) || coDuongTong(r->right, s - r->data);
}
void tatCaDuong(Node *r, vector<int> &cur) {             // mọi đường gốc → lá
    if (!r) return;
    cur.push_back(r->data);
    if (!r->left && !r->right) { for (int x : cur) cout << x << " "; cout << endl; }
    else { tatCaDuong(r->left, cur); tatCaDuong(r->right, cur); }
    cur.pop_back();                                      // quay lui
}
int maxPath(Node *r, int &kq) {                          // đường bất kỳ (không cần qua gốc/lá)
    if (!r) return 0;
    int l = max(0, maxPath(r->left, kq)), p = max(0, maxPath(r->right, kq));
    kq = max(kq, l + p + r->data);
    return r->data + max(l, p);
}
int main() {
    Node *r = build({1, 2, 3, 4, 5, -1, 6});
    cout << coDuongTong(r, 10) << coDuongTong(r, 9) << endl;      // 10
    vector<int> cur; tatCaDuong(r, cur);                 // 1 2 4 / 1 2 5 / 1 3 6
    int kq = INT_MIN; maxPath(r, kq);
    cout << kq << endl;                                  // 17 (5-2-1-3-6)
    return 0;
}
```

## Dạng 4.6: Tổ tiên chung gần nhất (LCA) và khoảng cách giữa hai nút

Nếu `a` và `b` nằm ở hai phía của một nút → nút đó là LCA. `dist(a,b) = dep(a) + dep(b) − 2·dep(LCA)`.

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
Node *lca(Node *r, int a, int b) {
    if (!r || r->data == a || r->data == b) return r;
    Node *l = lca(r->left, a, b), *p = lca(r->right, a, b);
    if (l && p) return r;                                // a, b ở hai phía
    return l ? l : p;
}
int doSau(Node *r, int x, int muc) {
    if (!r) return -1;
    if (r->data == x) return muc;
    int t = doSau(r->left, x, muc + 1);
    return t != -1 ? t : doSau(r->right, x, muc + 1);
}
bool tienToi(Node *r, int x) {                           // in các tổ tiên của x
    if (!r) return false;
    if (r->data == x) return true;
    if (tienToi(r->left, x) || tienToi(r->right, x)) { cout << r->data << " "; return true; }
    return false;
}
int main() {
    Node *r = build({1, 2, 3, 4, 5, -1, 6});
    cout << lca(r, 4, 5)->data << " " << lca(r, 4, 6)->data << endl;      // 2 1
    int a = 4, b = 6, l = lca(r, a, b)->data;
    cout << doSau(r, a, 0) + doSau(r, b, 0) - 2 * doSau(r, l, 0) << endl; // 4
    tienToi(r, 6); cout << endl;                         // 3 1
    return 0;
}
```

## Dạng 4.7: Đếm nút của cây hoàn chỉnh trong O(log² n)

Nếu độ cao nhánh trái cực trái = độ cao nhánh phải cực phải → cây hoàn hảo: `2^h − 1` nút. Ngược lại đệ quy hai bên.

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
int demHoanChinh(Node *r) {
    if (!r) return 0;
    int hl = 0, hr = 0;
    for (Node *p = r; p; p = p->left) hl++;
    for (Node *p = r; p; p = p->right) hr++;
    if (hl == hr) return (1 << hl) - 1;
    return 1 + demHoanChinh(r->left) + demHoanChinh(r->right);
}
int main() {
    Node *r = build({1, 2, 3, 4, 5, 6});
    cout << demHoanChinh(r) << endl;                     // 6
    return 0;
}
```

---

# 5. DỰNG CÂY, LƯU TRỮ VÀ BIẾN ĐỔI

## Dạng 5.1: Dựng cây từ hai phép duyệt (NLR + LNR) hoặc (LRN + LNR)

- **NLR + LNR**: phần tử đầu NLR là gốc; tìm gốc trong LNR → chia hai cây con.
- **LRN + LNR**: phần tử **cuối** LRN là gốc; dựng **cây phải trước**, rồi cây trái.
- Dùng `map` giá trị → chỉ số trong LNR để tìm gốc O(1) ⇒ tổng O(n).

```cpp
#include <iostream>
#include <vector>
#include <map>
using namespace std;

struct Node { int data; Node *left, *right; };
vector<int> nlr = {1, 2, 4, 5, 3, 6}, lnr = {4, 2, 5, 1, 3, 6}, lrn = {4, 5, 2, 6, 3, 1};
map<int, int> viTri;
int idx;

Node *dungTuNLR(int l, int r) {
    if (l > r) return NULL;
    Node *p = new Node{nlr[idx++], NULL, NULL};
    int m = viTri[p->data];
    p->left = dungTuNLR(l, m - 1);
    p->right = dungTuNLR(m + 1, r);
    return p;
}
Node *dungTuLRN(int l, int r) {
    if (l > r) return NULL;
    Node *p = new Node{lrn[idx--], NULL, NULL};
    int m = viTri[p->data];
    p->right = dungTuLRN(m + 1, r);                      // phải trước vì lùi từ cuối LRN
    p->left = dungTuLRN(l, m - 1);
    return p;
}
void LRN(Node *r) { if (r) { LRN(r->left); LRN(r->right); cout << r->data << " "; } }
void NLR(Node *r) { if (r) { cout << r->data << " "; NLR(r->left); NLR(r->right); } }

int main() {
    for (int i = 0; i < (int)lnr.size(); i++) viTri[lnr[i]] = i;
    idx = 0;
    LRN(dungTuNLR(0, 5)); cout << endl;                  // 4 5 2 6 3 1
    idx = 5;
    NLR(dungTuLRN(0, 5)); cout << endl;                  // 1 2 4 5 3 6
    return 0;
}
```

## Dạng 5.2: Tuần tự hoá và giải tuần tự hoá (Serialize / Deserialize)

Dùng NLR có đánh dấu nút rỗng (`#`) → duy nhất một cây.

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <sstream>
#include <string>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
void ghi(Node *r, string &s) {
    if (!r) { s += "# "; return; }
    s += to_string(r->data) + " ";
    ghi(r->left, s); ghi(r->right, s);
}
Node *doc(istringstream &in) {
    string t;
    if (!(in >> t) || t == "#") return NULL;
    Node *p = new Node{stoi(t), NULL, NULL};
    p->left = doc(in); p->right = doc(in);
    return p;
}
void LNR(Node *r) { if (r) { LNR(r->left); cout << r->data << " "; LNR(r->right); } }

int main() {
    Node *r = build({1, 2, 3, 4, 5, -1, 6});
    string s; ghi(r, s);
    cout << s << endl;                                   // 1 2 4 # # 5 # # 3 # 6 # #
    istringstream in(s);
    LNR(doc(in)); cout << endl;                          // 4 2 5 1 3 6
    return 0;
}
```

## Dạng 5.3: Dựng cây từ mảng cha (parent array) / từ danh sách cạnh

`parent[i]` = cha của `i` (`-1` cho gốc). Cây nhị phân: gán con trái trước, con phải sau.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *left, *right; };
void LNR(Node *r) { if (r) { LNR(r->left); cout << r->data << " "; LNR(r->right); } }

int main() {
    int parent[] = {-1, 0, 0, 1, 1, 2, 2}, n = 7;        // cây hoàn hảo 7 nút
    Node *nut[7], *goc = NULL;
    for (int i = 0; i < n; i++) nut[i] = new Node{i, NULL, NULL};
    for (int i = 0; i < n; i++) {
        if (parent[i] == -1) { goc = nut[i]; continue; }
        Node *p = nut[parent[i]];
        if (!p->left) p->left = nut[i]; else p->right = nut[i];
    }
    LNR(goc); cout << endl;                              // 3 1 4 0 5 2 6
    return 0;
}
```

## Dạng 5.4: Chuyển cây thành danh sách / giải phóng bộ nhớ

- **Giải phóng**: dùng **hậu thứ tự** (xoá con trước, nút sau).
- **Duỗi cây thành danh sách liên kết theo NLR (Flatten)**: gắn cây con phải vào nút phải nhất của cây con trái.

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *build(const vector<int> &a) {
    if (a.empty() || a[0] == -1) return NULL;
    Node *r = new Node{a[0], NULL, NULL};
    queue<Node *> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        Node *p = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { p->left = new Node{a[i], NULL, NULL}; q.push(p->left); } i++;
        if (i < a.size() && a[i] != -1) { p->right = new Node{a[i], NULL, NULL}; q.push(p->right); } i++;
    }
    return r;
}
void flatten(Node *r) {
    for (Node *cur = r; cur; cur = cur->right) {
        if (cur->left) {
            Node *pre = cur->left;
            while (pre->right) pre = pre->right;
            pre->right = cur->right;
            cur->right = cur->left; cur->left = NULL;
        }
    }
}
void xoa(Node *r) { if (r) { xoa(r->left); xoa(r->right); delete r; } }

int main() {
    Node *r = build({1, 2, 3, 4, 5, -1, 6});
    flatten(r);
    for (Node *p = r; p; p = p->right) cout << p->data << " ";    // 1 2 4 5 3 6
    cout << endl;
    xoa(r);
    return 0;
}
```

---

# 6. CÂY NHỊ PHÂN TÌM KIẾM (BST)

**Tính chất**: với mọi nút, **mọi giá trị cây con trái < nút < mọi giá trị cây con phải**. Hệ quả: LNR cho dãy tăng.

**Độ phức tạp** thêm / tìm / xoá: **O(h)**; trung bình O(log n) (dữ liệu ngẫu nhiên), xấu nhất O(n) khi cây suy biến (chèn dãy đã sắp xếp).

## Dạng 6.1: Thêm, tìm, xoá (3 trường hợp), min/max

Xoá nút `x`: (1) lá → xoá luôn; (2) một con → thay bằng con; (3) hai con → thay bằng **nút nhỏ nhất bên phải** (hoặc lớn nhất bên trái) rồi xoá nút đó.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *left, *right; };

Node *them(Node *r, int x) {
    if (!r) return new Node{x, NULL, NULL};
    if (x < r->data) r->left = them(r->left, x);
    else if (x > r->data) r->right = them(r->right, x);
    return r;
}
Node *tim(Node *r, int x) {
    while (r && r->data != x) r = x < r->data ? r->left : r->right;
    return r;
}
Node *minNode(Node *r) { while (r->left) r = r->left; return r; }
Node *maxNode(Node *r) { while (r->right) r = r->right; return r; }
Node *xoa(Node *r, int x) {
    if (!r) return NULL;
    if (x < r->data) r->left = xoa(r->left, x);
    else if (x > r->data) r->right = xoa(r->right, x);
    else {
        if (!r->left)  { Node *t = r->right; delete r; return t; }
        if (!r->right) { Node *t = r->left;  delete r; return t; }
        Node *k = minNode(r->right);
        r->data = k->data;
        r->right = xoa(r->right, k->data);
    }
    return r;
}
void LNR(Node *r) { if (r) { LNR(r->left); cout << r->data << " "; LNR(r->right); } }

int main() {
    Node *r = NULL;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) r = them(r, x);
    LNR(r); cout << endl;                                // 20 30 40 50 60 70 80
    r = xoa(r, 20); r = xoa(r, 70); r = xoa(r, 50);      // lá, hai con, gốc
    LNR(r); cout << endl;                                // 30 40 60 80
    cout << minNode(r)->data << " " << maxNode(r)->data << " " << (tim(r, 60) != NULL) << endl;   // 30 80 1
    return 0;
}
```

## Dạng 6.2: Kiểm tra BST hợp lệ

Truyền **khoảng hợp lệ** `(lo, hi)` xuống; không chỉ so sánh với con trực tiếp. (Hoặc kiểm tra LNR tăng ngặt.)

```cpp
#include <iostream>
#include <climits>
using namespace std;

struct Node { int data; Node *left, *right; };

bool laBST(Node *r, long long lo, long long hi) {
    if (!r) return true;
    if (r->data <= lo || r->data >= hi) return false;
    return laBST(r->left, lo, r->data) && laBST(r->right, r->data, hi);
}
int main() {
    Node a1{1, NULL, NULL}, a3{3, NULL, NULL}, a2{2, &a1, &a3};
    cout << laBST(&a2, LLONG_MIN, LLONG_MAX) << endl;    // 1
    // Cây "trông đúng" từng nút nhưng sai tổng thể: 5 → (3 → phải là 6), 8
    Node b6{6, NULL, NULL}, b3{3, NULL, &b6}, b8{8, NULL, NULL}, b5{5, &b3, &b8};
    cout << laBST(&b5, LLONG_MIN, LLONG_MAX) << endl;    // 0
    return 0;
}
```

## Dạng 6.3: Các truy vấn thứ tự: phần tử nhỏ thứ k, floor/ceil, kế tiếp/tiền nhiệm

- **Nhỏ thứ k**: LNR, đếm.
- **Floor(x)** = lớn nhất ≤ x; **Ceil(x)** = nhỏ nhất ≥ x: đi xuống, ghi nhận ứng viên.
- **Kế tiếp (successor)** = nhỏ nhất > x; **tiền nhiệm** = lớn nhất < x.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *them(Node *r, int x) {
    if (!r) return new Node{x, NULL, NULL};
    if (x < r->data) r->left = them(r->left, x); else r->right = them(r->right, x);
    return r;
}
void kNhoNhat(Node *r, int &k, int &kq) {
    if (!r || k == 0) return;
    kNhoNhat(r->left, k, kq);
    if (--k == 0) { kq = r->data; return; }
    kNhoNhat(r->right, k, kq);
}
int floor_(Node *r, int x) {                             // -1 nếu không tồn tại
    int kq = -1;
    while (r) {
        if (r->data == x) return x;
        if (r->data < x) { kq = r->data; r = r->right; } else r = r->left;
    }
    return kq;
}
int ceil_(Node *r, int x) {
    int kq = -1;
    while (r) {
        if (r->data == x) return x;
        if (r->data > x) { kq = r->data; r = r->left; } else r = r->right;
    }
    return kq;
}
int ketTiep(Node *r, int x) {                            // nhỏ nhất > x
    int kq = -1;
    while (r) { if (r->data > x) { kq = r->data; r = r->left; } else r = r->right; }
    return kq;
}
int tienNhiem(Node *r, int x) {                          // lớn nhất < x
    int kq = -1;
    while (r) { if (r->data < x) { kq = r->data; r = r->right; } else r = r->left; }
    return kq;
}
int main() {
    Node *r = NULL;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) r = them(r, x);
    int k = 3, kq = -1; kNhoNhat(r, k, kq);
    cout << kq << endl;                                  // 40
    cout << floor_(r, 65) << " " << ceil_(r, 65) << endl;        // 60 70
    cout << ketTiep(r, 40) << " " << tienNhiem(r, 60) << endl;   // 50 50
    return 0;
}
```

## Dạng 6.4: Tổ tiên chung gần nhất trong BST và tổng trong khoảng

LCA trong BST: đi xuống đến khi `a`, `b` tách ở hai phía – O(h), không cần đệ quy đầy đủ.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *them(Node *r, int x) {
    if (!r) return new Node{x, NULL, NULL};
    if (x < r->data) r->left = them(r->left, x); else r->right = them(r->right, x);
    return r;
}
Node *lcaBST(Node *r, int a, int b) {
    while (r) {
        if (a < r->data && b < r->data) r = r->left;
        else if (a > r->data && b > r->data) r = r->right;
        else return r;
    }
    return NULL;
}
int tongKhoang(Node *r, int lo, int hi) {                // cắt tỉa nhờ tính chất BST
    if (!r) return 0;
    if (r->data < lo) return tongKhoang(r->right, lo, hi);
    if (r->data > hi) return tongKhoang(r->left, lo, hi);
    return r->data + tongKhoang(r->left, lo, hi) + tongKhoang(r->right, lo, hi);
}
int main() {
    Node *r = NULL;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) r = them(r, x);
    cout << lcaBST(r, 20, 40)->data << " " << lcaBST(r, 20, 80)->data << endl;   // 30 50
    cout << tongKhoang(r, 25, 65) << endl;               // 180 (30+40+50+60)
    return 0;
}
```

## Dạng 6.5: Dựng BST từ mảng đã sắp (cân bằng) và từ duyệt NLR

- **Từ mảng đã sắp**: lấy phần tử giữa làm gốc → cây **cân bằng**, O(n).
- **Từ NLR**: truyền cận trên; mỗi phần tử chỉ vào cây một lần → O(n).

```cpp
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

struct Node { int data; Node *left, *right; };

Node *tuMangSapXep(const vector<int> &a, int l, int r) {
    if (l > r) return NULL;
    int m = (l + r) / 2;
    Node *p = new Node{a[m], NULL, NULL};
    p->left = tuMangSapXep(a, l, m - 1);
    p->right = tuMangSapXep(a, m + 1, r);
    return p;
}
int cao(Node *r) { return r ? 1 + max(cao(r->left), cao(r->right)) : 0; }

vector<int> pre = {50, 30, 20, 40, 70, 60, 80};
size_t idx = 0;
Node *tuNLR(int can) {                                    // cận trên của giá trị hợp lệ
    if (idx >= pre.size() || pre[idx] > can) return NULL;
    Node *p = new Node{pre[idx++], NULL, NULL};
    p->left = tuNLR(p->data);
    p->right = tuNLR(can);
    return p;
}
void LRN(Node *r) { if (r) { LRN(r->left); LRN(r->right); cout << r->data << " "; } }

int main() {
    vector<int> a = {1, 2, 3, 4, 5, 6, 7};
    cout << cao(tuMangSapXep(a, 0, 6)) << endl;          // 3
    LRN(tuNLR(INT_MAX)); cout << endl;                   // 20 40 30 60 80 70 50
    return 0;
}
```

## Dạng 6.6: Bộ duyệt BST (Iterator), Two Sum trong BST, chuyển thành "Greater Tree"

```cpp
#include <iostream>
#include <stack>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *them(Node *r, int x) {
    if (!r) return new Node{x, NULL, NULL};
    if (x < r->data) r->left = them(r->left, x); else r->right = them(r->right, x);
    return r;
}
struct BSTIterator {                                     // next() O(1) trung bình, bộ nhớ O(h)
    stack<Node *> st;
    BSTIterator(Node *r) { dayTrai(r); }
    void dayTrai(Node *p) { for (; p; p = p->left) st.push(p); }
    bool hasNext() { return !st.empty(); }
    int next() { Node *p = st.top(); st.pop(); dayTrai(p->right); return p->data; }
};
bool twoSum(Node *r, int target) {                       // hai con trỏ trên LNR tăng và giảm dần
    stack<Node *> a, b;
    for (Node *p = r; p; p = p->left) a.push(p);
    for (Node *p = r; p; p = p->right) b.push(p);
    while (!a.empty() && !b.empty() && a.top() != b.top()) {
        int s = a.top()->data + b.top()->data;
        if (s == target) return true;
        if (s < target) { Node *p = a.top()->right; a.pop(); for (; p; p = p->left) a.push(p); }
        else { Node *p = b.top()->left; b.pop(); for (; p; p = p->right) b.push(p); }
    }
    return false;
}
void greaterTree(Node *r, int &tong) {                   // LNR ngược (phải → nút → trái)
    if (!r) return;
    greaterTree(r->right, tong);
    tong += r->data; r->data = tong;
    greaterTree(r->left, tong);
}
void LNR(Node *r) { if (r) { LNR(r->left); cout << r->data << " "; LNR(r->right); } }

int main() {
    Node *r = NULL;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) r = them(r, x);
    BSTIterator it(r);
    while (it.hasNext()) cout << it.next() << " ";       // 20 30 40 50 60 70 80
    cout << endl;
    cout << twoSum(r, 90) << twoSum(r, 5) << endl;       // 10
    int tong = 0; greaterTree(r, tong);
    LNR(r); cout << endl;                                // 350 330 300 260 210 150 80
    return 0;
}
```

## Dạng 6.7: Khôi phục BST bị hoán đổi hai nút (Recover BST)

LNR phải tăng; chỗ **giảm** đầu tiên cho `first`, chỗ giảm cuối cùng cho `second`; hoán đổi giá trị hai nút đó.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *them(Node *r, int x) {
    if (!r) return new Node{x, NULL, NULL};
    if (x < r->data) r->left = them(r->left, x); else r->right = them(r->right, x);
    return r;
}
Node *tim(Node *r, int x) { while (r && r->data != x) r = x < r->data ? r->left : r->right; return r; }
Node *truoc = NULL, *first = NULL, *second = NULL;
void quet(Node *r) {
    if (!r) return;
    quet(r->left);
    if (truoc && truoc->data > r->data) { if (!first) first = truoc; second = r; }
    truoc = r;
    quet(r->right);
}
void LNR(Node *r) { if (r) { LNR(r->left); cout << r->data << " "; LNR(r->right); } }

int main() {
    Node *r = NULL;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) r = them(r, x);
    swap(tim(r, 20)->data, tim(r, 80)->data);            // làm hỏng BST
    LNR(r); cout << endl;                                // 80 30 40 50 60 70 20
    quet(r);
    swap(first->data, second->data);
    LNR(r); cout << endl;                                // 20 30 40 50 60 70 80
    return 0;
}
```

## Dạng 6.8: Đếm số BST khác nhau có n nút (số Catalan, QHĐ)

`F[n] = Σ_{i=1..n} F[i−1] · F[n−i]` (chọn gốc `i`).

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 5;
    long long F[20] = {1, 1};
    for (int i = 2; i <= n; i++) {
        F[i] = 0;
        for (int j = 1; j <= i; j++) F[i] += F[j - 1] * F[i - j];
    }
    cout << F[3] << " " << F[5] << endl;                 // 5 42
    return 0;
}
```

---

# 7. CÂY AVL

**Điều kiện**: với mọi nút, `|cao(trái) − cao(phải)| ≤ 1`. Thêm / xoá / tìm đều **O(log n)** (cây cao ≤ 1.44·log₂ n).

**Hệ số cân bằng** `bf = cao(trái) − cao(phải)`; sau khi thêm/xoá, từ dưới lên, nếu `|bf| > 1` thì **quay**:

| Trường hợp | Điều kiện | Cách xử lý |
|---|---|---|
| LL | `bf > 1` và `bf(con trái) ≥ 0` | quay phải tại nút |
| RR | `bf < −1` và `bf(con phải) ≤ 0` | quay trái tại nút |
| LR | `bf > 1` và `bf(con trái) < 0` | quay trái con trái, rồi quay phải |
| RL | `bf < −1` và `bf(con phải) > 0` | quay phải con phải, rồi quay trái |

## Dạng 7.1: Thêm, xoá, kiểm tra tính cân bằng

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Node { int data, h; Node *left, *right; };

int cao(Node *n) { return n ? n->h : 0; }
int bf(Node *n)  { return n ? cao(n->left) - cao(n->right) : 0; }
void capNhat(Node *n) { n->h = 1 + max(cao(n->left), cao(n->right)); }

Node *quayPhai(Node *y) {
    Node *x = y->left;
    y->left = x->right; x->right = y;
    capNhat(y); capNhat(x);
    return x;
}
Node *quayTrai(Node *x) {
    Node *y = x->right;
    x->right = y->left; y->left = x;
    capNhat(x); capNhat(y);
    return y;
}
Node *canBang(Node *n) {
    capNhat(n);
    int b = bf(n);
    if (b > 1) {
        if (bf(n->left) < 0) n->left = quayTrai(n->left);       // LR
        return quayPhai(n);                                     // LL
    }
    if (b < -1) {
        if (bf(n->right) > 0) n->right = quayPhai(n->right);    // RL
        return quayTrai(n);                                     // RR
    }
    return n;
}
Node *them(Node *n, int x) {
    if (!n) return new Node{x, 1, NULL, NULL};
    if (x < n->data) n->left = them(n->left, x);
    else if (x > n->data) n->right = them(n->right, x);
    else return n;
    return canBang(n);
}
Node *minNode(Node *n) { while (n->left) n = n->left; return n; }
Node *xoa(Node *n, int x) {
    if (!n) return NULL;
    if (x < n->data) n->left = xoa(n->left, x);
    else if (x > n->data) n->right = xoa(n->right, x);
    else {
        if (!n->left || !n->right) {
            Node *t = n->left ? n->left : n->right;
            delete n; return t;
        }
        Node *k = minNode(n->right);
        n->data = k->data;
        n->right = xoa(n->right, k->data);
    }
    return canBang(n);
}
bool laAVL(Node *n) {
    if (!n) return true;
    return abs(bf(n)) <= 1 && laAVL(n->left) && laAVL(n->right);
}
void NLR(Node *r) { if (r) { cout << r->data << " "; NLR(r->left); NLR(r->right); } }

int main() {
    Node *r = NULL;
    for (int x : {10, 20, 30, 40, 50, 25}) r = them(r, x);
    NLR(r); cout << endl;                                // 30 20 10 25 40 50
    r = xoa(r, 10);
    NLR(r); cout << endl;                                // 30 20 25 40 50
    cout << laAVL(r) << " " << cao(r) << endl;           // 1 3
    // Chèn 1000 số tăng dần: cây vẫn cao ~ log n (BST thường sẽ cao 1000)
    Node *t = NULL;
    for (int i = 1; i <= 1000; i++) t = them(t, i);
    cout << cao(t) << endl;                              // 10
    return 0;
}
```

---

# 8. HEAP – CÂY NHỊ PHÂN HOÀN CHỈNH TRONG MẢNG

**Max-heap**: mỗi nút ≥ hai con (gốc lớn nhất). **Min-heap**: mỗi nút ≤ hai con. Cây hoàn chỉnh → lưu **bằng mảng** (1-based: cha `i/2`, con `2i` và `2i+1`).

| Thao tác | Độ phức tạp |
|---|---|
| Xem gốc | O(1) |
| Thêm (sift-up) | O(log n) |
| Lấy gốc (sift-down) | O(log n) |
| **Xây heap từ mảng** (heapify từ nút giữa về gốc) | **O(n)** |
| Heap sort | O(n log n), bộ nhớ O(1) |

## Dạng 8.1: Min-heap tự cài: thêm, lấy nhỏ nhất, xây heap O(n), heap sort

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int h[100], n = 0;

void siftUp(int i) {
    while (i > 1 && h[i] < h[i / 2]) { swap(h[i], h[i / 2]); i /= 2; }
}
void siftDown(int i) {
    while (2 * i <= n) {
        int c = 2 * i;
        if (c + 1 <= n && h[c + 1] < h[c]) c++;          // con nhỏ hơn
        if (h[i] <= h[c]) break;
        swap(h[i], h[c]); i = c;
    }
}
void push(int x) { h[++n] = x; siftUp(n); }
int pop() { int top = h[1]; h[1] = h[n--]; siftDown(1); return top; }

int main() {
    for (int x : {5, 3, 8, 1, 9, 2}) push(x);
    while (n) cout << pop() << " ";                      // 1 2 3 5 8 9
    cout << endl;

    // Xây heap từ mảng bất kỳ trong O(n)
    int a[] = {9, 4, 7, 1, 2, 6};
    n = 6; for (int i = 1; i <= n; i++) h[i] = a[i - 1];
    for (int i = n / 2; i >= 1; i--) siftDown(i);
    cout << h[1] << endl;                                // 1
    return 0;
}
```

## Dạng 8.2: Dùng `priority_queue` – K phần tử lớn nhất, trung vị của luồng dữ liệu

- **K lớn nhất**: min-heap kích thước K.
- **Trung vị luồng**: max-heap (nửa nhỏ) + min-heap (nửa lớn), cân bằng kích thước.

```cpp
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    // K phần tử lớn nhất
    int a[] = {3, 2, 1, 5, 6, 4}, n = 6, k = 2;
    priority_queue<int, vector<int>, greater<int>> mh;
    for (int i = 0; i < n; i++) { mh.push(a[i]); if ((int)mh.size() > k) mh.pop(); }
    cout << mh.top() << endl;                            // 5 (phần tử lớn thứ 2)

    // Trung vị của luồng
    priority_queue<int> lo;                              // nửa nhỏ
    priority_queue<int, vector<int>, greater<int>> hi;   // nửa lớn
    for (int x : {5, 15, 1, 3}) {
        lo.push(x); hi.push(lo.top()); lo.pop();
        if (hi.size() > lo.size()) { lo.push(hi.top()); hi.pop(); }
        double med = lo.size() > hi.size() ? lo.top() : (lo.top() + hi.top()) / 2.0;
        cout << med << " ";                              // 5 10 5 4
    }
    cout << endl;
    return 0;
}
```

---

# 9. CÂY BIỂU THỨC

Nút lá = toán hạng, nút trong = toán tử. Duyệt: **NLR → tiền tố**, **LNR → trung tố** (cần ngoặc), **LRN → hậu tố**. Tính giá trị bằng **hậu thứ tự**.

## Dạng 9.1: Dựng từ biểu thức hậu tố, tính giá trị, in ba dạng

```cpp
#include <iostream>
#include <stack>
#include <string>
using namespace std;

struct Node { char c; Node *left, *right; };

Node *dungTuHauTo(const string &s) {
    stack<Node *> st;
    for (char c : s) {
        if (isdigit(c)) st.push(new Node{c, NULL, NULL});
        else {
            Node *r = st.top(); st.pop();
            Node *l = st.top(); st.pop();
            st.push(new Node{c, l, r});
        }
    }
    return st.top();
}
int tinh(Node *r) {
    if (isdigit(r->c)) return r->c - '0';
    int a = tinh(r->left), b = tinh(r->right);
    switch (r->c) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        default:  return a / b;
    }
}
void tienTo(Node *r) { if (r) { cout << r->c; tienTo(r->left); tienTo(r->right); } }
void hauTo(Node *r)  { if (r) { hauTo(r->left); hauTo(r->right); cout << r->c; } }
void trungTo(Node *r) {
    if (!r) return;
    bool toanTu = !isdigit(r->c);
    if (toanTu) cout << "(";
    trungTo(r->left); cout << r->c; trungTo(r->right);
    if (toanTu) cout << ")";
}
int main() {
    Node *r = dungTuHauTo("23+4*");                      // (2+3)*4
    tienTo(r);  cout << endl;                            // *+234
    trungTo(r); cout << endl;                            // ((2+3)*4)
    hauTo(r);   cout << endl;                            // 23+4*
    cout << tinh(r) << endl;                             // 20
    return 0;
}
```

---

# 10. BẢNG NHẬN DẠNG ĐỀ BÀI

| Dấu hiệu trong đề | Kỹ thuật | Mục |
|---|---|---|
| "In các nút theo thứ tự…" (tiền/trung/hậu) | duyệt đệ quy / stack | 2 |
| "Theo từng mức", "chiều rộng", "nhìn từ phải/trên" | BFS với `size` của mức, toạ độ `hd` | 3 |
| "Chiều cao", "số lá", "tổng", "đếm" | đệ quy hậu thứ tự | 4.1 |
| "Cây có cân bằng không?" | trả độ cao, `-1` khi lỗi (O(n)) | 4.2 |
| "Đường đi dài nhất giữa hai nút" | độ cao trái + phải tại mỗi nút | 4.3 |
| "Hai cây giống nhau / đối xứng / cây con / đảo cây" | đệ quy song song hai cây | 4.4 |
| "Tổng đường đi từ gốc tới lá", "đường đi có tổng lớn nhất" | đệ quy mang tổng; trả "nhánh tốt nhất" | 4.5 |
| "Tổ tiên chung", "khoảng cách giữa hai nút" | LCA | 4.6 |
| Cho **hai phép duyệt**, dựng cây | NLR/LRN + LNR + `map` | 5.1 |
| "Lưu cây vào file / chuỗi", gửi qua mạng | serialize NLR có `#` | 5.2 |
| BST: tìm/thêm/xoá, "nhỏ thứ k", floor/ceil, kế tiếp | đi theo so sánh, LNR | 6 |
| "Cây có phải BST?" | truyền khoảng `(lo, hi)` | 6.2 |
| "Hai nút bị đổi chỗ trong BST" | quét LNR, tìm hai chỗ giảm | 6.7 |
| "Số BST khác nhau n nút" | Catalan (QHĐ) | 6.8 |
| Cần thêm/xoá/tìm **luôn O(log n)** | AVL / `set`, `map` | 7 |
| "K lớn nhất", "lấy nhỏ nhất liên tục", Dijkstra, Huffman | heap / `priority_queue` | 8 |
| "Biểu thức", "chuyển tiền tố/trung tố/hậu tố" | cây biểu thức + stack | 9 |

**Mẹo chọn cách duyệt**
- Cần thông tin **từ con báo lên cha** (độ cao, tổng, đường kính) → **hậu thứ tự** (đệ quy trả giá trị).
- Cần truyền thông tin **từ cha xuống con** (khoảng hợp lệ, tổng còn lại, độ sâu) → thêm **tham số** cho hàm đệ quy.
- Cần **từng mức** → BFS với `size` của mức đầu vòng lặp.
- Cây rất sâu (10⁵–10⁶ nút, dạng đường thẳng) → tránh đệ quy: dùng stack tường minh hoặc Morris.

---

# 11. LỖI SINH VIÊN HAY MẮC

1. **Quên điều kiện dừng** `if (!r) return …` → truy cập con trỏ NULL, crash.
2. **Không khởi tạo con trỏ** `left`/`right` = `NULL` khi tạo nút → con trỏ rác, duyệt vào vùng nhớ ngẫu nhiên.
3. **Thêm/xoá nút nhưng truyền con trỏ theo giá trị** (`Node *r`) mà hàm cần sửa gốc → phải `Node *&r` hoặc **trả về gốc mới** (`r = them(r, x)`).
4. **Kiểm tra BST chỉ so sánh với hai con trực tiếp** → bỏ sót vi phạm ở các tầng sâu (phải truyền khoảng `(lo, hi)`).
5. **Xoá nút BST có hai con**: quên xoá nút kế tiếp ở cây con phải sau khi sao chép giá trị; hoặc quên giải phóng nút.
6. **Tính cây cân bằng bằng cách gọi `cao()` ở mỗi nút** → O(n²); dùng hàm trả độ cao hoặc `-1`.
7. **Nhầm độ cao tính theo nút và theo cạnh** (lệch 1) – thống nhất quy ước, nhất là khi tính đường kính.
8. **Hậu thứ tự không đệ quy sai**: không kiểm tra `last` (nút vừa in) → in nút trước khi xong cây con phải hoặc lặp vô hạn.
9. **Dựng cây từ hai phép duyệt**: dùng NLR + LRN (không đủ thông tin); quên rằng LRN dựng **cây phải trước**; dữ liệu có phần tử trùng (không dựng duy nhất được).
10. **BFS theo mức quên lấy `size` trước vòng lặp** (dùng `q.size()` trong điều kiện vòng for sau khi queue đã thay đổi).
11. **Đệ quy sâu** với cây suy biến lớn → tràn stack.
12. **AVL**: quên cập nhật chiều cao sau khi quay (cập nhật nút **dưới** trước, **trên** sau); nhầm bốn trường hợp LL/LR/RR/RL; khi **xoá** phải xét `bf(con) ≥ 0` (không chỉ `> 0`).
13. **Heap**: chỉ số 0-based mà dùng công thức 1-based (`2i`, `2i+1`); `siftDown` chọn nhầm con lớn hơn thay vì nhỏ hơn (min-heap).
14. **LCA**: giả sử cả hai nút luôn tồn tại trong cây; áp dụng thuật toán BST cho cây nhị phân thường.
15. **Dùng `int` cho cận `lo`, `hi`** khi kiểm tra BST và nút có giá trị `INT_MIN`/`INT_MAX` → dùng `long long`.
16. **Rò rỉ bộ nhớ**: `new` nhiều nút nhưng không `delete` (xoá theo hậu thứ tự); với bài thi thường bỏ qua, nhưng nên nhắc sinh viên.

---

## Tài liệu tham khảo

- Nguyễn Duy Phương, Nguyễn Mạnh Sơn. *Bài giảng Cấu trúc dữ liệu và giải thuật*, Chương 5 (Cây nhị phân). Học viện Công nghệ Bưu chính Viễn thông, 2020.
- Cormen, Leiserson, Rivest, Stein. *Introduction to Algorithms*, các chương Binary Search Trees, Red-Black Trees, Heapsort.
- Sedgewick, Wayne. *Algorithms*, chương Searching (BST, balanced trees).
