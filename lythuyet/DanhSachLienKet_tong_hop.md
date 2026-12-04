# TỔNG HỢP CÁC DẠNG BÀI DANH SÁCH LIÊN KẾT (LINKED LIST) – C++

> Mỗi dạng gồm: **nhận dạng → ý tưởng → độ phức tạp → code mẫu C++ hoàn chỉnh**.
> Mỗi đoạn code là một chương trình độc lập, đã biên dịch thử với `g++ -std=c++17 -Wall -Wextra`.
> Để code mẫu gọn, hầu hết chương trình **không `delete` toàn bộ danh sách ở cuối** (hệ điều hành thu hồi khi thoát); khi viết thư viện thật phải giải phóng bộ nhớ (xem mục 11).

## Mục lục

1. [Khái niệm, so sánh, độ phức tạp](#1-khái-niệm-so-sánh-độ-phức-tạp)
2. [Cài đặt cơ bản: đơn, kép, vòng, mảng, STL](#2-cài-đặt-cơ-bản)
3. [Hai con trỏ nhanh – chậm](#3-hai-con-trỏ-nhanh--chậm)
4. [Đảo ngược danh sách](#4-đảo-ngược-danh-sách)
5. [Trộn và sắp xếp](#5-trộn-và-sắp-xếp)
6. [Xoá, lọc, loại trùng](#6-xoá-lọc-loại-trùng)
7. [Sắp xếp lại các nút](#7-sắp-xếp-lại-các-nút)
8. [Số học trên danh sách](#8-số-học-trên-danh-sách)
9. [Ứng dụng nâng cao](#9-ứng-dụng-nâng-cao)
10. [Bảng nhận dạng đề bài](#10-bảng-nhận-dạng-đề-bài)
11. [Lỗi sinh viên hay mắc](#11-lỗi-sinh-viên-hay-mắc)

---

# 1. KHÁI NIỆM, SO SÁNH, ĐỘ PHỨC TẠP

## 1.1 Các loại danh sách liên kết

| Loại | Nút | Đặc điểm |
|---|---|---|
| **Đơn** (singly) | `data, next` | đi một chiều; tiết kiệm bộ nhớ |
| **Kép** (doubly) | `data, prev, next` | đi hai chiều; xoá một nút **đã biết địa chỉ** trong `O(1)` |
| **Vòng** (circular) | nút cuối trỏ về đầu | duyệt lặp vô hạn, bài Josephus, round-robin |
| **Mảng chỉ số** (cursor) | `val[i], nxt[i]` | không cấp phát động; dùng trong thi đấu |

## 1.2 So sánh với mảng

| Thao tác | Mảng | DSLK đơn | DSLK kép |
|---|---|---|---|
| Truy cập phần tử thứ `i` | **O(1)** | O(n) | O(n) |
| Thêm/xoá ở đầu | O(n) | **O(1)** | **O(1)** |
| Thêm cuối (có `tail`) | O(1) amortized | **O(1)** | **O(1)** |
| Thêm/xoá giữa **khi đã có con trỏ** | O(n) | O(1) thêm sau / O(n) xoá | **O(1)** |
| Tìm kiếm | O(n) | O(n) | O(n) |
| Bộ nhớ | gọn, liên tục (thân thiện cache) | thêm 1 con trỏ/nút | thêm 2 con trỏ/nút |

> Trong thi đấu, mảng/`vector` thường nhanh hơn do cache; DSLK dùng khi cần **chèn/xoá nhiều ở giữa với con trỏ đã có** (LRU cache, trình soạn thảo, hoán vị Josephus) hoặc bài kiểm tra kỹ năng con trỏ.

## 1.3 Ba kỹ thuật cốt lõi

1. **Nút giả (dummy / sentinel) ở đầu**: bỏ phân biệt "xoá/thêm ở đầu".
2. **Hai con trỏ nhanh–chậm** (`slow`, `fast`): tìm giữa, phát hiện chu trình, phần tử thứ k từ cuối.
3. **Đảo hướng con trỏ / nối lại**: đảo ngược, tách–ghép, trộn.

Luôn vẽ hình các mũi tên và **lưu `next` trước khi sửa** con trỏ.

---

# 2. CÀI ĐẶT CƠ BẢN

## Dạng 2.1: Danh sách liên kết đơn đầy đủ (thêm, xoá, tìm, độ dài, giải phóng)

Con trỏ-tới-con-trỏ `Node **pp` giúp xoá mà không cần xử lý riêng nút đầu.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *next; };
Node *head = NULL;

void addFirst(int x) { head = new Node{x, head}; }
void addLast(int x) {
    Node *p = new Node{x, NULL};
    if (!head) { head = p; return; }
    Node *q = head;
    while (q->next) q = q->next;
    q->next = p;
}
bool insertAt(int pos, int x) {                       // pos từ 0 .. n
    if (pos < 0) return false;
    if (pos == 0) { addFirst(x); return true; }
    Node *q = head;
    for (int i = 0; i < pos - 1 && q; i++) q = q->next;
    if (!q) return false;
    q->next = new Node{x, q->next};
    return true;
}
void delFirst() { if (!head) return; Node *p = head; head = head->next; delete p; }
void delLast() {
    if (!head) return;
    if (!head->next) { delete head; head = NULL; return; }
    Node *q = head;
    while (q->next->next) q = q->next;
    delete q->next; q->next = NULL;
}
bool delValue(int x) {                                // xoá lần xuất hiện đầu tiên
    Node **pp = &head;
    while (*pp && (*pp)->data != x) pp = &(*pp)->next;
    if (!*pp) return false;
    Node *t = *pp; *pp = t->next; delete t;
    return true;
}
Node *find(int x) { for (Node *p = head; p; p = p->next) if (p->data == x) return p; return NULL; }
int length() { int c = 0; for (Node *p = head; p; p = p->next) c++; return c; }
void in() { for (Node *p = head; p; p = p->next) cout << p->data << " "; cout << endl; }
void clear() { while (head) delFirst(); }

int main() {
    addFirst(3); addFirst(2); addFirst(1); in();      // 1 2 3
    addLast(4); addLast(5); in();                     // 1 2 3 4 5
    insertAt(2, 99); in();                            // 1 2 99 3 4 5
    delFirst(); in();                                 // 2 99 3 4 5
    delLast(); in();                                  // 2 99 3 4
    delValue(99); in();                               // 2 3 4
    cout << (find(3) ? "co" : "khong") << " " << length() << endl;   // co 3
    clear();
    return 0;
}
```

## Dạng 2.2: Nút giả (dummy head) – xoá mọi giá trị, chèn vào danh sách có thứ tự

Với nút giả `dummy`, **không cần** `if (p == head)`.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *removeAll(Node *head, int val) {
    Node dummy{0, head}; Node *p = &dummy;
    while (p->next) {
        if (p->next->val == val) { Node *t = p->next; p->next = t->next; delete t; }
        else p = p->next;
    }
    return dummy.next;
}
Node *insertSorted(Node *head, int x) {
    Node dummy{0, head}; Node *p = &dummy;
    while (p->next && p->next->val < x) p = p->next;
    p->next = new Node{x, p->next};
    return dummy.next;
}
int main() {
    Node *h = build({1, 2, 6, 3, 4, 5, 6});
    h = removeAll(h, 6); in(h);                       // 1 2 3 4 5
    Node *s = build({1, 3, 5});
    s = insertSorted(s, 4); in(s);                    // 1 3 4 5
    s = insertSorted(s, 0); in(s);                    // 0 1 3 4 5
    s = insertSorted(s, 9); in(s);                    // 0 1 3 4 5 9
    return 0;
}
```

## Dạng 2.3: Các phép toán đệ quy trên danh sách

Danh sách là cấu trúc **đệ quy**: `list = nút đầu + list(phần còn lại)`. Hữu ích để viết nhanh, nhưng độ sâu = độ dài (tràn stack nếu `n` ~ 10⁵–10⁶).

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

int dem(Node *h) { return h ? 1 + dem(h->next) : 0; }
int tong(Node *h) { return h ? h->val + tong(h->next) : 0; }
int lonNhat(Node *h) { return h->next ? max(h->val, lonNhat(h->next)) : h->val; }
Node *xoaTatCa(Node *h, int x) {                      // trả về đầu mới
    if (!h) return NULL;
    h->next = xoaTatCa(h->next, x);
    if (h->val == x) { Node *r = h->next; delete h; return r; }
    return h;
}
int main() {
    Node *h = build({3, 1, 4, 1, 5});
    cout << dem(h) << " " << tong(h) << " " << lonNhat(h) << endl;   // 5 14 5
    h = xoaTatCa(h, 1); in(h);                                       // 3 4 5
    return 0;
}
```

## Dạng 2.4: Danh sách liên kết kép (thêm/xoá O(1) khi có con trỏ, đảo ngược)

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *prev, *next; };
Node *head = NULL, *tail = NULL;

Node *pushBack(int x) {
    Node *p = new Node{x, tail, NULL};
    if (tail) tail->next = p; else head = p;
    tail = p; return p;
}
Node *pushFront(int x) {
    Node *p = new Node{x, NULL, head};
    if (head) head->prev = p; else tail = p;
    head = p; return p;
}
void popFront() {
    if (!head) return;
    Node *p = head; head = p->next;
    if (head) head->prev = NULL; else tail = NULL;
    delete p;
}
void popBack() {
    if (!tail) return;
    Node *p = tail; tail = p->prev;
    if (tail) tail->next = NULL; else head = NULL;
    delete p;
}
Node *insertAfter(Node *p, int x) {
    Node *q = new Node{x, p, p->next};
    if (p->next) p->next->prev = q; else tail = q;
    p->next = q; return q;
}
void erase(Node *p) {                                  // O(1), biết sẵn địa chỉ nút
    if (p->prev) p->prev->next = p->next; else head = p->next;
    if (p->next) p->next->prev = p->prev; else tail = p->prev;
    delete p;
}
void reverseList() {
    for (Node *p = head; p; p = p->prev) swap(p->prev, p->next);   // sau swap, p->prev là nút kế tiếp cũ
    swap(head, tail);
}
void inXuoi() { for (Node *p = head; p; p = p->next) cout << p->data << " "; cout << endl; }
void inNguoc() { for (Node *p = tail; p; p = p->prev) cout << p->data << " "; cout << endl; }

int main() {
    pushBack(1); Node *n2 = pushBack(2); pushBack(3); pushFront(0);
    inXuoi(); inNguoc();                               // 0 1 2 3  /  3 2 1 0
    erase(n2); inXuoi();                               // 0 1 3
    insertAfter(head->next, 7); inXuoi();              // 0 1 7 3
    popBack(); inXuoi();                               // 0 1 7
    popFront(); inXuoi();                              // 1 7
    reverseList(); inXuoi();                           // 7 1
    return 0;
}
```

## Dạng 2.5: Danh sách kép có nút canh vòng (sentinel) – không cần kiểm tra NULL

`nil->next` = đầu, `nil->prev` = cuối; danh sách rỗng khi `nil->next == nil`. Mọi thao tác chỉ còn **một** trường hợp.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *prev, *next; };
Node *nil;

void init() { nil = new Node{0, NULL, NULL}; nil->prev = nil->next = nil; }
Node *insertAfter(Node *p, int x) {
    Node *q = new Node{x, p, p->next};
    p->next->prev = q; p->next = q;
    return q;
}
void erase(Node *p) { p->prev->next = p->next; p->next->prev = p->prev; delete p; }
void pushBack(int x) { insertAfter(nil->prev, x); }
void pushFront(int x) { insertAfter(nil, x); }
void inXuoi() { for (Node *p = nil->next; p != nil; p = p->next) cout << p->data << " "; cout << endl; }
void inNguoc() { for (Node *p = nil->prev; p != nil; p = p->prev) cout << p->data << " "; cout << endl; }

int main() {
    init();
    pushBack(1); pushBack(2); pushBack(3); pushFront(0);
    inXuoi();                                          // 0 1 2 3
    erase(nil->next->next);                            // xoá số 1
    inXuoi();                                          // 0 2 3
    pushBack(4); inNguoc();                            // 4 3 2 0
    return 0;
}
```

## Dạng 2.6: Danh sách liên kết vòng (con trỏ `tail`) và bài toán Josephus

Chỉ giữ `tail`; `tail->next` là đầu ⇒ thêm đầu và thêm cuối **đều O(1)**.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *next; };
Node *tail = NULL;

void pushBack(int x) {
    Node *p = new Node{x, NULL};
    if (!tail) { p->next = p; tail = p; }
    else { p->next = tail->next; tail->next = p; tail = p; }
}
void pushFront(int x) {
    Node *p = new Node{x, NULL};
    if (!tail) { p->next = p; tail = p; }
    else { p->next = tail->next; tail->next = p; }
}
void in() {
    if (!tail) return;
    Node *p = tail->next;
    do { cout << p->data << " "; p = p->next; } while (p != tail->next);
    cout << endl;
}
void josephus(int n, int k) {
    Node *last = NULL, *first = NULL;
    for (int i = 1; i <= n; i++) {                     // dựng vòng 1..n
        Node *p = new Node{i, NULL};
        if (!first) first = p; else last->next = p;
        last = p;
    }
    last->next = first;
    Node *prev = last;                                 // prev luôn đứng ngay trước người bị xét
    while (prev->next != prev) {
        for (int i = 1; i < k; i++) prev = prev->next;
        Node *d = prev->next;
        cout << d->data << " ";
        prev->next = d->next; delete d;
    }
    cout << "-> " << prev->data << endl;
}
int main() {
    pushBack(1); pushBack(2); pushBack(3); pushFront(0);
    in();                                              // 0 1 2 3
    josephus(7, 3);                                    // 3 6 2 7 5 1 -> 4
    return 0;
}
```

## Dạng 2.7: Danh sách liên kết cài bằng mảng (cursor / forward-star)

Không dùng `new`: nút là chỉ số trong mảng; `-1` là NULL. Rất quen thuộc trong thi đấu (danh sách kề, bảng băm xích).

```cpp
#include <iostream>
using namespace std;

const int N = 100;
int val[N], nxt[N], head = -1, cnt = 0;

int newNode(int x) { val[cnt] = x; nxt[cnt] = -1; return cnt++; }
int addFirst(int x) { int p = newNode(x); nxt[p] = head; head = p; return p; }
int insertAfter(int p, int x) { int q = newNode(x); nxt[q] = nxt[p]; nxt[p] = q; return q; }
void in() { for (int p = head; p != -1; p = nxt[p]) cout << val[p] << " "; cout << endl; }

int main() {
    addFirst(1); int b = addFirst(2); addFirst(3);
    in();                                              // 3 2 1
    insertAfter(b, 9); in();                           // 3 2 9 1
    return 0;
}
```

## Dạng 2.8: `std::list` và `std::forward_list` – các thao tác có sẵn

`list` là DSLK kép: `push/pop_front/back`, `insert`, `erase`, **`splice`** (nối nút O(1)), `sort`, `merge`, `unique`, `remove`, `remove_if`, `reverse`. Iterator **không bị mất hiệu lực** khi chèn/xoá phần tử khác.

```cpp
#include <iostream>
#include <list>
#include <iterator>
using namespace std;

void in(const list<int> &l) { for (int x : l) cout << x << " "; cout << endl; }

int main() {
    list<int> l = {3, 1, 2, 3, 3};
    l.push_front(0); in(l);                            // 0 3 1 2 3 3
    l.sort(); in(l);                                   // 0 1 2 3 3 3
    l.unique(); in(l);                                 // 0 1 2 3
    l.remove(2); in(l);                                // 0 1 3
    l.reverse(); in(l);                                // 3 1 0

    list<int> a = {1, 2, 3}, b = {10, 20};
    a.splice(next(a.begin()), b);                      // nối nguyên b vào sau phần tử đầu của a, O(1)
    in(a); cout << b.size() << endl;                   // 1 10 20 2 3  /  0

    list<int> x = {1, 4, 7}, y = {2, 3, 9};
    x.merge(y); in(x);                                 // 1 2 3 4 7 9

    list<int> c = {1, 2, 3, 4, 5, 6};
    for (auto it = c.begin(); it != c.end();) {        // xoá khi duyệt: dùng giá trị trả về của erase
        if (*it % 2 == 0) it = c.erase(it); else ++it;
    }
    in(c);                                             // 1 3 5
    c.remove_if([](int v) { return v > 3; }); in(c);   // 1 3
    return 0;
}
```

---

# 3. HAI CON TRỎ NHANH – CHẬM

`slow` đi 1 bước, `fast` đi 2 bước. Khi `fast` tới cuối, `slow` ở **giữa**. Độ phức tạp `O(n)`, bộ nhớ `O(1)`.

## Dạng 3.1: Nút giữa và nút thứ k từ cuối

- Nút giữa: danh sách chẵn có **hai** nút giữa (chọn nút thứ nhất hay thứ hai tuỳ đề → thay điều kiện lặp).
- Thứ k từ cuối: cho `fast` đi trước `k` bước, rồi hai con trỏ cùng đi; khi `fast` hết, `slow` ở đúng vị trí.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
Node *giuaThuHai(Node *h) {                              // chẵn: nút giữa thứ hai
    Node *s = h, *f = h;
    while (f && f->next) { s = s->next; f = f->next->next; }
    return s;
}
Node *giuaThuNhat(Node *h) {                             // chẵn: nút giữa thứ nhất
    Node *s = h, *f = h;
    while (f->next && f->next->next) { s = s->next; f = f->next->next; }
    return s;
}
Node *thuKTuCuoi(Node *h, int k) {
    Node *f = h, *s = h;
    for (int i = 0; i < k; i++) f = f->next;
    while (f) { s = s->next; f = f->next; }
    return s;
}
int main() {
    Node *a = build({1, 2, 3, 4, 5}), *b = build({1, 2, 3, 4, 5, 6});
    cout << giuaThuHai(a)->val << " " << giuaThuHai(b)->val << " " << giuaThuNhat(b)->val << endl;   // 3 4 3
    cout << thuKTuCuoi(a, 2)->val << endl;                // 4
    return 0;
}
```

## Dạng 3.2: Phát hiện chu trình, tìm nút bắt đầu chu trình, độ dài chu trình (Floyd)

1. `slow`/`fast` gặp nhau ⇒ có chu trình.
2. Đặt một con trỏ về `head`, cả hai cùng đi 1 bước ⇒ gặp nhau tại **nút bắt đầu chu trình** (chứng minh: khoảng cách từ head tới điểm vào = khoảng cách từ điểm gặp tới điểm vào theo chiều đi).
3. Từ điểm gặp đi một vòng đếm số nút ⇒ độ dài chu trình.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
Node *gap(Node *h) {
    Node *s = h, *f = h;
    while (f && f->next) {
        s = s->next; f = f->next->next;
        if (s == f) return s;
    }
    return NULL;
}
Node *batDau(Node *h) {
    Node *m = gap(h);
    if (!m) return NULL;
    Node *p = h;
    while (p != m) { p = p->next; m = m->next; }
    return p;
}
int doDaiChuTrinh(Node *h) {
    Node *m = gap(h);
    if (!m) return 0;
    int c = 1;
    for (Node *p = m->next; p != m; p = p->next) c++;
    return c;
}
int main() {
    Node *h = build({1, 2, 3, 4, 5});
    Node *t = h; while (t->next) t = t->next;
    t->next = h->next->next;                             // nối nút 5 về nút 3
    cout << (gap(h) ? "co" : "khong") << " " << batDau(h)->val << " " << doDaiChuTrinh(h) << endl;   // co 3 3
    Node *k = build({1, 2, 3});
    cout << (gap(k) ? "co" : "khong") << " " << doDaiChuTrinh(k) << endl;                            // khong 0
    return 0;
}
```

## Dạng 3.3: Kiểm tra danh sách đối xứng (Palindrome List) – O(n) thời gian, O(1) bộ nhớ

Tìm giữa → **đảo nửa sau** → so sánh hai nửa → **đảo lại** nửa sau để khôi phục.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }
Node *rev(Node *h) {
    Node *prev = NULL;
    while (h) { Node *nx = h->next; h->next = prev; prev = h; h = nx; }
    return prev;
}
bool doiXung(Node *h) {
    if (!h || !h->next) return true;
    Node *s = h, *f = h;
    while (f->next && f->next->next) { s = s->next; f = f->next->next; }   // s: nút giữa thứ nhất
    Node *nuaSau = rev(s->next);
    bool ok = true;
    for (Node *p = h, *q = nuaSau; q; p = p->next, q = q->next)
        if (p->val != q->val) { ok = false; break; }
    s->next = rev(nuaSau);                                                 // khôi phục
    return ok;
}
int main() {
    Node *a = build({1, 2, 2, 1}), *b = build({1, 2, 3}), *c = build({1, 2, 3, 2, 1});
    cout << doiXung(a) << doiXung(b) << doiXung(c) << endl;               // 101
    in(c);                                                                 // 1 2 3 2 1 (đã khôi phục)
    return 0;
}
```

## Dạng 3.4: Giao điểm của hai danh sách (Intersection of Two Lists)

Hai con trỏ `p`, `q`; khi hết danh sách của mình thì **nhảy sang đầu danh sách kia**. Cả hai đi cùng quãng `lenA + lenB` nên gặp nhau tại giao điểm (hoặc cùng `NULL`). `O(n + m)`, `O(1)`.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
Node *giaoDiem(Node *a, Node *b) {
    Node *p = a, *q = b;
    while (p != q) {
        p = p ? p->next : b;
        q = q ? q->next : a;
    }
    return p;
}
int main() {
    Node *chung = build({8, 4, 5});
    Node *a = build({4, 1}), *b = build({5, 6, 1});
    a->next->next = chung; b->next->next->next = chung;   // A: 4 1 8 4 5   B: 5 6 1 8 4 5
    Node *g = giaoDiem(a, b);
    cout << (g ? g->val : -1) << endl;                    // 8
    Node *c = build({1, 2}), *d = build({3});
    cout << (giaoDiem(c, d) ? "co" : "khong") << endl;    // khong
    return 0;
}
```

---

# 4. ĐẢO NGƯỢC DANH SÁCH

## Dạng 4.1: Đảo ngược toàn bộ (lặp và đệ quy), in ngược không sửa danh sách

Lặp: ba con trỏ `prev, cur, nx`. Đệ quy: đảo phần sau, rồi `h->next->next = h`.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *rev(Node *h) {
    Node *prev = NULL;
    while (h) { Node *nx = h->next; h->next = prev; prev = h; h = nx; }
    return prev;
}
Node *revDeQuy(Node *h) {
    if (!h || !h->next) return h;
    Node *r = revDeQuy(h->next);
    h->next->next = h; h->next = NULL;
    return r;
}
void inNguoc(Node *h) { if (!h) return; inNguoc(h->next); cout << h->val << " "; }

int main() {
    Node *h = build({1, 2, 3, 4, 5});
    inNguoc(h); cout << endl;                              // 5 4 3 2 1 (danh sách không đổi)
    h = rev(h); in(h);                                     // 5 4 3 2 1
    h = revDeQuy(h); in(h);                                // 1 2 3 4 5
    return 0;
}
```

## Dạng 4.2: Đảo đoạn từ vị trí m đến n (Reverse Between)

Dùng nút giả; `pre` đứng trước vị trí `m`; lặp `n − m` lần **chuyển nút kế tiếp của `cur` lên ngay sau `pre`**.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *daoDoan(Node *h, int m, int n) {                     // vị trí tính từ 1
    Node dummy{0, h}; Node *pre = &dummy;
    for (int i = 1; i < m; i++) pre = pre->next;
    Node *cur = pre->next;
    for (int i = 0; i < n - m; i++) {
        Node *nx = cur->next;
        cur->next = nx->next;
        nx->next = pre->next;
        pre->next = nx;
    }
    return dummy.next;
}
int main() {
    Node *h = build({1, 2, 3, 4, 5});
    h = daoDoan(h, 2, 4); in(h);                           // 1 4 3 2 5
    return 0;
}
```

## Dạng 4.3: Đảo ngược theo từng nhóm k nút (Reverse in k-Group)

Đủ `k` nút thì đảo, **không đủ thì giữ nguyên**. Đệ quy: xử lý phần sau trước, rồi đảo `k` nút đầu và nối vào kết quả đã có.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *daoNhom(Node *h, int k) {
    Node *p = h; int c = 0;
    while (p && c < k) { p = p->next; c++; }
    if (c < k) return h;                                   // không đủ k nút
    Node *prev = daoNhom(p, k);                            // đầu của phần đã xử lý phía sau
    Node *cur = h;
    for (int i = 0; i < k; i++) { Node *nx = cur->next; cur->next = prev; prev = cur; cur = nx; }
    return prev;
}
int main() {
    in(daoNhom(build({1, 2, 3, 4, 5}), 2));                // 2 1 4 3 5
    in(daoNhom(build({1, 2, 3, 4, 5}), 3));                // 3 2 1 4 5
    return 0;
}
```

---

# 5. TRỘN VÀ SẮP XẾP

## Dạng 5.1: Trộn hai danh sách đã sắp xếp

Nút giả + con trỏ đuôi; nối nút nhỏ hơn; nối phần còn lại. `O(n + m)`, **không cấp phát nút mới**.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *tron(Node *a, Node *b) {
    Node dummy{0, NULL}; Node *t = &dummy;
    while (a && b) {
        if (a->val <= b->val) { t->next = a; a = a->next; }     // <= để ổn định
        else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}
Node *tronDeQuy(Node *a, Node *b) {
    if (!a) return b;
    if (!b) return a;
    if (a->val <= b->val) { a->next = tronDeQuy(a->next, b); return a; }
    b->next = tronDeQuy(a, b->next); return b;
}
int main() {
    in(tron(build({1, 2, 4}), build({1, 3, 4})));            // 1 1 2 3 4 4
    in(tronDeQuy(build({1, 5, 9}), build({2, 3, 10})));      // 1 2 3 5 9 10
    return 0;
}
```

## Dạng 5.2: Trộn K danh sách đã sắp xếp

Hàng đợi ưu tiên (min-heap) lưu **đầu hiện tại** của mỗi danh sách: `O(N log K)`.

```cpp
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

struct Cmp { bool operator()(Node *a, Node *b) const { return a->val > b->val; } };
Node *tronK(vector<Node *> ds) {
    priority_queue<Node *, vector<Node *>, Cmp> pq;
    for (Node *p : ds) if (p) pq.push(p);
    Node dummy{0, NULL}; Node *t = &dummy;
    while (!pq.empty()) {
        Node *p = pq.top(); pq.pop();
        t->next = p; t = p;
        if (p->next) pq.push(p->next);
    }
    t->next = NULL;
    return dummy.next;
}
int main() {
    in(tronK({build({1, 4, 5}), build({1, 3, 4}), build({2, 6})}));    // 1 1 2 3 4 4 5 6
    return 0;
}
```
> Cách khác: trộn **chia để trị** từng cặp `O(N log K)`.

## Dạng 5.3: Sắp xếp danh sách bằng Merge Sort (O(n log n), O(log n) ngăn xếp)

Merge sort là thuật toán sắp xếp **tự nhiên** cho DSLK: chia bằng `slow/fast`, trộn bằng nối nút. (Quick sort/heap sort cần truy cập ngẫu nhiên nên không hợp.)

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *tron(Node *a, Node *b) {
    Node dummy{0, NULL}; Node *t = &dummy;
    while (a && b) {
        if (a->val <= b->val) { t->next = a; a = a->next; }
        else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}
Node *sortList(Node *h) {
    if (!h || !h->next) return h;
    Node *s = h, *f = h->next;                              // s dừng ở nút giữa thứ nhất
    while (f && f->next) { s = s->next; f = f->next->next; }
    Node *b = s->next; s->next = NULL;                      // cắt đôi
    return tron(sortList(h), sortList(b));
}
int main() {
    in(sortList(build({4, 2, 1, 3, 5, -1})));               // -1 1 2 3 4 5
    return 0;
}
```

## Dạng 5.4: Sắp xếp chèn trên danh sách (Insertion Sort List)

Lấy từng nút khỏi danh sách cũ và **chèn vào danh sách kết quả** đã sắp. `O(n²)` nhưng đơn giản, tốt khi gần như đã sắp xếp.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *sapChen(Node *h) {
    Node dummy{0, NULL};
    while (h) {
        Node *nx = h->next;                                 // lưu trước khi sửa h->next
        Node *pos = &dummy;
        while (pos->next && pos->next->val <= h->val) pos = pos->next;     // <= : ổn định
        h->next = pos->next; pos->next = h;
        h = nx;
    }
    return dummy.next;
}
int main() {
    in(sapChen(build({4, 2, 1, 3})));                       // 1 2 3 4
    return 0;
}
```

---

# 6. XOÁ, LỌC, LOẠI TRÙNG

## Dạng 6.1: Loại phần tử trùng

- **Đã sắp xếp, giữ một bản**: so sánh với nút kế tiếp.
- **Đã sắp xếp, chỉ giữ giá trị xuất hiện đúng một lần**: dùng nút giả, xoá **cả nhóm** trùng.
- **Chưa sắp xếp**: `unordered_set` các giá trị đã gặp.

```cpp
#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *giuMotBan(Node *h) {                                  // đã sắp xếp
    for (Node *p = h; p && p->next;) {
        if (p->val == p->next->val) { Node *t = p->next; p->next = t->next; delete t; }
        else p = p->next;
    }
    return h;
}
Node *chiGiuDuyNhat(Node *h) {                              // đã sắp xếp
    Node dummy{0, h}; Node *pre = &dummy, *cur = h;
    while (cur) {
        if (cur->next && cur->val == cur->next->val) {
            int v = cur->val;
            while (cur && cur->val == v) { Node *t = cur; cur = cur->next; delete t; }
            pre->next = cur;
        } else { pre = cur; cur = cur->next; }
    }
    return dummy.next;
}
Node *chuaSapXep(Node *h) {                                 // giữ lần xuất hiện đầu tiên
    unordered_set<int> da;
    Node dummy{0, h}; Node *pre = &dummy;
    while (pre->next) {
        Node *c = pre->next;
        if (da.count(c->val)) { pre->next = c->next; delete c; }
        else { da.insert(c->val); pre = c; }
    }
    return dummy.next;
}
int main() {
    in(giuMotBan(build({1, 1, 2, 3, 3})));                  // 1 2 3
    in(chiGiuDuyNhat(build({1, 2, 3, 3, 4, 4, 5})));        // 1 2 5
    in(chuaSapXep(build({3, 1, 3, 2, 1})));                 // 3 1 2
    return 0;
}
```

## Dạng 6.2: Xoá nút thứ n từ cuối; xoá nút khi chỉ có con trỏ tới nó; đổi cặp; xoay

- **Xoá thứ n từ cuối**: nút giả + hai con trỏ cách nhau `n`; `slow` dừng ngay **trước** nút cần xoá.
- **Xoá nút chỉ biết địa chỉ** (không phải nút cuối): chép giá trị nút kế tiếp vào, xoá nút kế tiếp.
- **Đổi chỗ từng cặp nút kề nhau**: sửa liên kết, không chỉ đổi giá trị.
- **Xoay phải `k` vị trí**: nối thành vòng, cắt tại vị trí `n − k mod n`.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *xoaThuNTuCuoi(Node *h, int n) {
    Node d{0, h}; Node *f = &d, *s = &d;
    for (int i = 0; i < n; i++) f = f->next;
    while (f->next) { f = f->next; s = s->next; }
    Node *t = s->next; s->next = t->next; delete t;
    return d.next;
}
void xoaNut(Node *p) {                                      // p không phải nút cuối
    Node *t = p->next;
    p->val = t->val; p->next = t->next; delete t;
}
Node *doiCap(Node *h) {
    Node d{0, h}; Node *p = &d;
    while (p->next && p->next->next) {
        Node *a = p->next, *b = a->next;
        a->next = b->next; b->next = a; p->next = b;
        p = a;
    }
    return d.next;
}
Node *xoayPhai(Node *h, int k) {
    if (!h || !h->next || k == 0) return h;
    int n = 1; Node *t = h;
    while (t->next) { t = t->next; n++; }
    k %= n;
    if (k == 0) return h;
    t->next = h;                                            // nối vòng
    Node *p = h;
    for (int i = 0; i < n - k - 1; i++) p = p->next;
    h = p->next; p->next = NULL;
    return h;
}
int main() {
    in(xoaThuNTuCuoi(build({1, 2, 3, 4, 5}), 2));           // 1 2 3 5
    Node *h = build({4, 5, 1, 9});
    xoaNut(h->next); in(h);                                 // 4 1 9
    in(doiCap(build({1, 2, 3, 4})));                        // 2 1 4 3
    in(doiCap(build({1, 2, 3})));                           // 2 1 3
    in(xoayPhai(build({1, 2, 3, 4, 5}), 2));                // 4 5 1 2 3
    return 0;
}
```

---

# 7. SẮP XẾP LẠI CÁC NÚT

## Dạng 7.1: Phân hoạch quanh giá trị x; gộp nút theo vị trí lẻ/chẵn

- **Partition**: hai danh sách phụ (nhỏ hơn `x` / còn lại), giữ **thứ tự tương đối**, rồi nối.
- **Odd-Even**: nối các nút ở vị trí lẻ trước, vị trí chẵn sau (theo **vị trí**, không theo giá trị).

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *phanHoach(Node *h, int x) {
    Node d1{0, NULL}, d2{0, NULL};
    Node *a = &d1, *b = &d2;
    for (; h; h = h->next) {
        if (h->val < x) { a->next = h; a = h; }
        else { b->next = h; b = h; }
    }
    b->next = NULL;                                         // quên dòng này → tạo chu trình
    a->next = d2.next;
    return d1.next;
}
Node *leChan(Node *h) {
    if (!h || !h->next) return h;
    Node *odd = h, *even = h->next, *dauChan = even;
    while (even && even->next) {
        odd->next = even->next; odd = odd->next;
        even->next = odd->next; even = even->next;
    }
    odd->next = dauChan;
    return h;
}
int main() {
    in(phanHoach(build({1, 4, 3, 2, 5, 2}), 3));            // 1 2 2 4 3 5
    in(leChan(build({1, 2, 3, 4, 5})));                     // 1 3 5 2 4
    return 0;
}
```

## Dạng 7.2: Sắp lại xen kẽ đầu–cuối (Reorder List): L0 → Ln → L1 → Ln−1 …

Ba bước kinh điển: **tìm giữa → đảo nửa sau → trộn xen kẽ**.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }
Node *rev(Node *h) {
    Node *prev = NULL;
    while (h) { Node *nx = h->next; h->next = prev; prev = h; h = nx; }
    return prev;
}
void sapXen(Node *h) {
    if (!h || !h->next) return;
    Node *s = h, *f = h;
    while (f->next && f->next->next) { s = s->next; f = f->next->next; }
    Node *b = rev(s->next); s->next = NULL;                 // nửa sau đã đảo, cắt khỏi nửa trước
    Node *a = h;
    while (b) {
        Node *an = a->next, *bn = b->next;
        a->next = b; b->next = an;
        a = an; b = bn;
    }
}
int main() {
    Node *a = build({1, 2, 3, 4}); sapXen(a); in(a);        // 1 4 2 3
    Node *b = build({1, 2, 3, 4, 5}); sapXen(b); in(b);     // 1 5 2 4 3
    return 0;
}
```

---

# 8. SỐ HỌC TRÊN DANH SÁCH

## Dạng 8.1: Cộng hai số lớn (chữ số lưu ngược) và cộng thêm 1 (chữ số lưu xuôi)

- **Lưu ngược** (chữ số hàng đơn vị ở đầu): cộng từng cặp nút + nhớ.
- **Lưu xuôi** (chữ số hàng cao ở đầu), cộng 1: đệ quy tới cuối, trả **nhớ** lên.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next; };
Node *build(const vector<int> &v) {
    Node dummy{0, NULL}; Node *t = &dummy;
    for (int x : v) { t->next = new Node{x, NULL}; t = t->next; }
    return dummy.next;
}
void in(Node *h) { for (; h; h = h->next) cout << h->val << " "; cout << endl; }

Node *cong(Node *a, Node *b) {
    Node dummy{0, NULL}; Node *t = &dummy; int nho = 0;
    while (a || b || nho) {
        int s = nho;
        if (a) { s += a->val; a = a->next; }
        if (b) { s += b->val; b = b->next; }
        t->next = new Node{s % 10, NULL}; t = t->next;
        nho = s / 10;
    }
    return dummy.next;
}
int congMot(Node *h) {                                      // trả về nhớ
    if (!h) return 1;
    int s = h->val + congMot(h->next);
    h->val = s % 10;
    return s / 10;
}
int main() {
    in(cong(build({2, 4, 3}), build({5, 6, 4})));           // 7 0 8     (342 + 465 = 807)
    in(cong(build({9, 9}), build({1})));                    // 0 0 1     (99 + 1 = 100)
    Node *h = build({1, 2, 9});
    if (congMot(h)) h = new Node{1, h};
    in(h);                                                  // 1 3 0
    Node *g = build({9, 9});
    if (congMot(g)) g = new Node{1, g};
    in(g);                                                  // 1 0 0
    return 0;
}
```

## Dạng 8.2: Cộng hai đa thức (danh sách các số hạng theo số mũ giảm dần)

Nút `(hệ số, số mũ)`. Trộn kiểu **hai con trỏ**: mũ lớn hơn thì lấy trước; mũ bằng nhau thì **cộng hệ số**, bỏ nếu bằng 0.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Term { int c, e; Term *next; };
Term *build(const vector<pair<int,int>> &v) {
    Term dummy{0, 0, NULL}; Term *t = &dummy;
    for (auto &p : v) { t->next = new Term{p.first, p.second, NULL}; t = t->next; }
    return dummy.next;
}
void in(Term *h) {
    if (!h) { cout << 0 << endl; return; }
    for (; h; h = h->next) cout << h->c << "x^" << h->e << (h->next ? " + " : "");
    cout << endl;
}
Term *cong(Term *a, Term *b) {
    Term dummy{0, 0, NULL}; Term *t = &dummy;
    auto them = [&](int c, int e) { t->next = new Term{c, e, NULL}; t = t->next; };
    while (a && b) {
        if (a->e > b->e) { them(a->c, a->e); a = a->next; }
        else if (a->e < b->e) { them(b->c, b->e); b = b->next; }
        else {
            int s = a->c + b->c;
            if (s) them(s, a->e);
            a = a->next; b = b->next;
        }
    }
    for (; a; a = a->next) them(a->c, a->e);
    for (; b; b = b->next) them(b->c, b->e);
    return dummy.next;
}
int main() {
    Term *p = build({{5, 3}, {4, 2}, {2, 0}});              // 5x^3 + 4x^2 + 2
    Term *q = build({{3, 2}, {7, 1}, {1, 0}});              // 3x^2 + 7x + 1
    in(cong(p, q));                                         // 5x^3 + 7x^2 + 7x^1 + 3x^0
    in(cong(build({{2, 1}}), build({{-2, 1}})));            // 0
    return 0;
}
```

---

# 9. ỨNG DỤNG NÂNG CAO

## Dạng 9.1: Sao chép danh sách có con trỏ ngẫu nhiên (Copy List with Random Pointer)

Không dùng bảng băm, `O(1)` bộ nhớ phụ: **(1)** chèn bản sao ngay sau mỗi nút gốc; **(2)** gán `random` cho bản sao = `gốc->random->next`; **(3)** tách hai danh sách.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int val; Node *next, *random; };

Node *sao(Node *h) {
    if (!h) return NULL;
    for (Node *p = h; p; p = p->next->next) p->next = new Node{p->val, p->next, NULL};   // 1
    for (Node *p = h; p; p = p->next->next)                                              // 2
        if (p->random) p->next->random = p->random->next;
    Node *nh = h->next;                                                                  // 3
    for (Node *p = h; p; p = p->next) {
        Node *c = p->next;
        p->next = c->next;
        if (c->next) c->next = c->next->next;
    }
    return nh;
}
void in(Node *h) {
    for (; h; h = h->next) {
        cout << h->val << "(";
        if (h->random) cout << h->random->val; else cout << "-";
        cout << ") ";
    }
    cout << endl;
}
int main() {
    int v[] = {7, 13, 11, 10, 1}, r[] = {-1, 0, 4, 2, 0};
    vector<Node *> n;
    for (int x : v) n.push_back(new Node{x, NULL, NULL});
    for (int i = 0; i < 5; i++) { if (i + 1 < 5) n[i]->next = n[i + 1]; if (r[i] >= 0) n[i]->random = n[r[i]]; }
    Node *c = sao(n[0]);
    in(n[0]);                                              // 7(-) 13(7) 11(1) 10(11) 1(7)
    in(c);                                                 // 7(-) 13(7) 11(1) 10(11) 1(7)
    cout << (c != n[0] && c->next != n[1] ? "khac nut" : "trung nut") << endl;    // khac nut
    return 0;
}
```

## Dạng 9.2: LRU Cache (DSLK kép + bảng băm) – mọi thao tác O(1)

- Danh sách kép giữ **thứ tự dùng gần đây**: đầu = mới nhất, cuối = lâu nhất.
- Bảng băm `key → iterator` tới nút trong danh sách.
- `get`/`put` đưa nút lên đầu bằng `splice` (O(1), **không làm mất hiệu lực iterator**); đầy thì xoá nút cuối.

```cpp
#include <iostream>
#include <list>
#include <unordered_map>
using namespace std;

struct LRU {
    int cap;
    list<pair<int,int>> l;                                 // (key, value)
    unordered_map<int, list<pair<int,int>>::iterator> mp;
    LRU(int c) : cap(c) {}
    int get(int k) {
        auto it = mp.find(k);
        if (it == mp.end()) return -1;
        l.splice(l.begin(), l, it->second);                // đưa lên đầu
        return it->second->second;
    }
    void put(int k, int v) {
        auto it = mp.find(k);
        if (it != mp.end()) { it->second->second = v; l.splice(l.begin(), l, it->second); return; }
        if ((int)l.size() == cap) { mp.erase(l.back().first); l.pop_back(); }
        l.push_front({k, v});
        mp[k] = l.begin();
    }
};
int main() {
    LRU c(2);
    c.put(1, 1); c.put(2, 2);
    cout << c.get(1) << " ";                               // 1
    c.put(3, 3);                                           // loại khoá 2
    cout << c.get(2) << " ";                               // -1
    c.put(4, 4);                                           // loại khoá 1
    cout << c.get(1) << " " << c.get(3) << " " << c.get(4) << endl;   // -1 3 4
    return 0;
}
```

---

# 10. BẢNG NHẬN DẠNG ĐỀ BÀI

| Dấu hiệu trong đề | Kỹ thuật | Mục |
|---|---|---|
| Cài đặt thêm/xoá/tìm cơ bản | Duyệt + con trỏ, `Node **pp` | 2.1 |
| Xoá/chèn mà không muốn xử lý riêng nút đầu | **Nút giả** | 2.2 |
| Xoá/chèn `O(1)` khi biết địa chỉ nút, duyệt hai chiều | DSLK **kép** (nên có sentinel) | 2.4, 2.5 |
| Vòng tròn, loại người thứ k, round-robin | DSLK **vòng** | 2.6 |
| Không được `new`, số nút ≤ 10⁶ | Cài bằng **mảng chỉ số** | 2.7 |
| Nút giữa, thứ k từ cuối | `slow/fast`, hai con trỏ cách nhau k | 3.1 |
| "Có chu trình không / chu trình bắt đầu ở đâu" | **Floyd** | 3.2 |
| Đối xứng, `O(1)` bộ nhớ | Giữa + đảo nửa sau | 3.3 |
| Hai danh sách chung đuôi | Hai con trỏ đổi đầu | 3.4 |
| Đảo toàn bộ / đoạn / theo nhóm k | `prev–cur–nx`, chuyển nút lên đầu đoạn | 4 |
| Hai (nhiều) danh sách đã sắp xếp | Trộn bằng nối nút; K danh sách → heap | 5.1, 5.2 |
| Sắp xếp danh sách `O(n log n)` | **Merge sort** | 5.3 |
| Loại trùng, giữ giá trị duy nhất | Nút giả, xoá cả nhóm; set nếu chưa sắp xếp | 6.1 |
| "Thứ n từ cuối" cần xoá; xoay; đổi cặp | Nút giả + hai con trỏ | 6.2 |
| Tách theo điều kiện giữ thứ tự tương đối | Hai danh sách phụ rồi nối | 7.1 |
| Xen kẽ đầu–cuối | Giữa + đảo + trộn | 7.2 |
| Số lớn, chữ số trong danh sách | Cộng từng nút kèm nhớ | 8.1 |
| Đa thức thưa | Trộn theo số mũ | 8.2 |
| Sao chép cấu trúc có con trỏ phụ | Xen nút sao, rồi tách | 9.1 |
| Cache, "gần đây nhất", `O(1)` mỗi thao tác | DSLK kép + bảng băm | 9.2 |

**Mẹo vẽ hình**: với mỗi bài, vẽ danh sách 4–5 nút, đánh dấu từng con trỏ (`prev`, `cur`, `nx`...) và thứ tự các phép gán. Phép gán sau **không được phá** thông tin mà phép gán sau nữa còn cần.

---

# 11. LỖI SINH VIÊN HAY MẮC

1. **Dereference `NULL`**: `p->next->next` khi `p->next` có thể `NULL`; điều kiện vòng lặp `while (f->next->next)` thay vì `while (f && f->next)`.
2. **Mất danh sách vì gán sai thứ tự**: `cur->next = prev` trước khi lưu `nx = cur->next`.
3. **Không cập nhật `head`** khi xoá/thêm ở đầu (truyền `Node *head` theo giá trị rồi gán trong hàm). Phải trả về đầu mới, truyền `Node *&head` hoặc dùng nút giả.
4. **Không cập nhật `tail`** khi xoá nút cuối hoặc khi danh sách trở nên rỗng (DSLK có `tail`).
5. **Quên `next = NULL`** cho nút cuối sau khi tách/ghép (ví dụ `phanHoach`, đảo nửa sau) → vòng lặp vô hạn do tạo **chu trình**.
6. **Rò rỉ bộ nhớ / dùng sau khi `delete`**: `delete p; p = p->next;` (đọc `p->next` sau khi xoá). Phải lưu `next` trước.
7. **Xoá nút trong lúc duyệt** mà vẫn `++it` trên iterator đã bị xoá (với `std::list`: dùng `it = l.erase(it)`).
8. **Đếm sai khi tìm giữa** của danh sách chẵn (nút giữa thứ nhất hay thứ hai) và khi đếm `k` từ cuối (lệch một).
9. **Floyd**: không kiểm tra cả `fast` và `fast->next` trước khi `fast = fast->next->next`.
10. **Đảo đoạn/nhóm**: quên nối đoạn đã đảo với **phần trước** và **phần sau**; không dùng nút giả khi `m = 1`.
11. **Hàm xoá nút chỉ biết địa chỉ** áp dụng cho **nút cuối** (không có nút kế để chép) – phải nêu điều kiện hoặc dùng cách khác.
12. **Danh sách kép**: quên cập nhật **cả hai** liên kết (`prev` của nút sau và `next` của nút trước); quên trường hợp đầu/cuối (dùng sentinel để tránh).
13. **Danh sách vòng**: dùng `while (p != head)` làm không in được nút đầu → dùng `do { … } while (p != head)`; điều kiện dừng khi còn một nút `p->next == p`.
14. **Đệ quy trên danh sách dài** (≥ 10⁵ nút) tràn stack → chuyển sang lặp.
15. **Sao chép nông (shallow copy)**: gán `Node *b = a;` chỉ sao chép **con trỏ**, không sao chép danh sách; cần cấp phát lại từng nút (deep copy), đặc biệt khi có `random`/`prev`.
16. **Dùng DSLK khi `vector` đủ tốt**: truy cập ngẫu nhiên, cache; thi đấu thường dùng mảng + chỉ số, hoặc `std::list` chỉ khi cần `splice`/iterator ổn định.

---

## Tài liệu tham khảo

- Nguyễn Duy Phương, Nguyễn Mạnh Sơn. *Bài giảng Cấu trúc dữ liệu và giải thuật*, Chương 4 (Ngăn xếp, hàng đợi, danh sách liên kết). Học viện Công nghệ Bưu chính Viễn thông, 2020.
- Cormen, Leiserson, Rivest, Stein. *Introduction to Algorithms*, Chương 10 (Elementary Data Structures).
- Các bài LeetCode kinh điển về danh sách liên kết (Reverse, Merge, Cycle, Reorder, LRU Cache, Copy List with Random Pointer).
