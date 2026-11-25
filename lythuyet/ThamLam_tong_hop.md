# TỔNG HỢP CÁC DẠNG BÀI THUẬT TOÁN THAM LAM (GREEDY) – C++

> Mỗi dạng gồm: **nhận dạng → chiến lược tham lam → vì sao đúng → độ phức tạp → code mẫu C++ hoàn chỉnh**.
> Code viết theo phong cách C-style, mỗi đoạn là một chương trình độc lập, đã biên dịch thử với `g++ -std=c++17`.

## Mục lục

1. [Khung tổng quát và cách chứng minh](#1-khung-tổng-quát-và-cách-chứng-minh)
2. [Nhóm A – Lập lịch và bài toán khoảng (interval)](#2-nhóm-a--lập-lịch-và-bài-toán-khoảng)
3. [Nhóm B – Chọn theo tỷ lệ / mệnh giá](#3-nhóm-b--chọn-theo-tỷ-lệ--mệnh-giá)
4. [Nhóm C – Ghép cặp bằng sắp xếp và hai con trỏ](#4-nhóm-c--ghép-cặp-bằng-sắp-xếp-và-hai-con-trỏ)
5. [Nhóm D – Tham lam với hàng đợi ưu tiên (heap)](#5-nhóm-d--tham-lam-với-hàng-đợi-ưu-tiên-heap)
6. [Nhóm E – Số và xâu](#6-nhóm-e--số-và-xâu)
7. [Nhóm F – Mảng số và bài toán đường đi](#7-nhóm-f--mảng-số-và-bài-toán-đường-đi)
8. [Nhóm G – Đồ thị (Kruskal, Prim, Dijkstra)](#8-nhóm-g--đồ-thị)
9. [Khi tham lam SAI – phản ví dụ](#9-khi-tham-lam-sai--phản-ví-dụ)
10. [Bảng nhận dạng đề bài](#10-bảng-nhận-dạng-đề-bài)
11. [Lỗi sinh viên hay mắc](#11-lỗi-sinh-viên-hay-mắc)

---

# 1. KHUNG TỔNG QUÁT VÀ CÁCH CHỨNG MINH

## 1.1 Ý tưởng

Thuật toán tham lam xây dựng nghiệm từng bước; ở mỗi bước chọn **phương án tốt nhất tại thời điểm đó** (tối ưu cục bộ) và **không bao giờ xét lại**. Hiệu quả vì không phải duyệt không gian nghiệm, nhưng **chỉ đúng khi bài toán có hai tính chất**:

1. **Tính chất lựa chọn tham lam**: tồn tại một nghiệm tối ưu toàn cục chứa lựa chọn tham lam đầu tiên.
2. **Cấu trúc con tối ưu**: sau khi chọn, phần còn lại là bài toán con cùng dạng và nghiệm tối ưu của nó ghép với lựa chọn đã chọn cho nghiệm tối ưu toàn cục.

## 1.2 Năm thành phần (theo bài giảng)

| Thành phần | Ý nghĩa |
|---|---|
| Tập ứng viên | các phần tử có thể được chọn (hoạt động, đồ vật, mệnh giá...) |
| Hàm chọn | chọn ứng viên "tốt nhất" (thường là **tiêu chí sắp xếp**) |
| Hàm khả thi | ứng viên có thêm vào nghiệm được không (không xung đột, còn chỗ...) |
| Hàm mục tiêu | giá trị của nghiệm (số hoạt động, tổng giá trị...) |
| Hàm nghiệm | khi nào nghiệm hoàn chỉnh |

## 1.3 Mẫu chung

```
sắp xếp ứng viên theo tiêu chí tham lam;
nghiệm = rỗng;
for (mỗi ứng viên c theo thứ tự) {
    if (khả_thi(nghiệm, c)) thêm c vào nghiệm;
}
```

**Độ phức tạp thường gặp**: O(n log n) do sắp xếp (hoặc O(n log n) do heap).

## 1.4 Cách chứng minh tham lam đúng

| Kỹ thuật | Ý tưởng | Ví dụ |
|---|---|---|
| **Đổi chỗ (exchange argument)** | lấy một nghiệm tối ưu bất kỳ, biến đổi từng bước thành nghiệm tham lam mà không làm xấu đi | chọn hoạt động, lập lịch |
| **Tham lam luôn dẫn trước (stays ahead)** | sau mỗi bước, nghiệm tham lam không kém bất kỳ nghiệm nào khác | chọn khoảng, đường đi |
| **Cấu trúc con tối ưu** | chứng minh bài con sau lựa chọn đầu vẫn tối ưu | Huffman |
| **Bất đẳng thức hoán vị** | ghép lớn–lớn, nhỏ–nhỏ cho tổng tích lớn nhất/ghép lệch nhỏ nhất | ghép hai dãy |
| **Matroid** | tập độc lập có tính chất trao đổi → tham lam theo trọng số luôn tối ưu | Kruskal, lập lịch có hạn chót |

> Nếu không chứng minh được và không có phản ví dụ → **thử với dữ liệu nhỏ, so với vét cạn/QHĐ**. Tham lam rất dễ "trông đúng nhưng sai".

---

# 2. NHÓM A – LẬP LỊCH VÀ BÀI TOÁN KHOẢNG

## Dạng A1: Chọn nhiều hoạt động nhất không giao nhau (Activity Selection)

**Chiến lược**: sắp theo thời gian **kết thúc** tăng dần; chọn hoạt động đầu tiên, rồi chọn hoạt động có `bắt đầu ≥ kết thúc của hoạt động vừa chọn`.
**Vì sao đúng**: hoạt động kết thúc sớm nhất để lại nhiều chỗ nhất cho phần còn lại (đổi chỗ).
**Độ phức tạp**: O(n log n).

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct HD { int s, f, id; };
bool cmp(HD a, HD b) { return a.f < b.f; }

int main() {
    int n = 6;
    HD h[] = {{1,2,1},{3,4,2},{0,6,3},{5,7,4},{8,9,5},{5,9,6}};
    sort(h, h + n, cmp);
    int last = -1, dem = 0;
    for (int i = 0; i < n; i++)
        if (h[i].s >= last) { cout << h[i].id << " "; last = h[i].f; dem++; }
    cout << "\nSo hoat dong: " << dem << endl;        // 1 2 4 5 ; 4
    return 0;
}
```

> Sắp theo thời gian **bắt đầu** hoặc theo **độ dài ngắn nhất** đều **sai** (phản ví dụ ở mục 9).

## Dạng A2: Số phòng họp / số sân ga tối thiểu (Meeting Rooms II / Minimum Platforms)

**Chiến lược**: sắp theo thời gian bắt đầu; dùng min-heap lưu thời gian kết thúc của các phòng đang dùng; nếu cuộc họp mới bắt đầu sau `top` thì tái sử dụng phòng đó.
**Độ phức tạp**: O(n log n).

```cpp
#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<pair<int,int>> h = {{900,910},{940,1200},{950,1120},{1100,1130},{1500,1900},{1800,2000}};
    sort(h.begin(), h.end());                               // theo giờ bắt đầu
    priority_queue<int, vector<int>, greater<int>> pq;      // giờ kết thúc nhỏ nhất ở đỉnh
    int toiDa = 0;
    for (auto &x : h) {
        if (!pq.empty() && pq.top() <= x.first) pq.pop();   // dùng lại phòng
        pq.push(x.second);
        toiDa = max(toiDa, (int)pq.size());
    }
    cout << toiDa << endl;                                   // 3
    return 0;
}
```

**Cách khác (hai mảng sắp riêng)**:

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n = 6, bd[] = {900, 940, 950, 1100, 1500, 1800}, kt[] = {910, 1200, 1120, 1130, 1900, 2000};
    sort(bd, bd + n); sort(kt, kt + n);
    int i = 0, j = 0, cur = 0, best = 0;
    while (i < n) {
        if (bd[i] <= kt[j]) { cur++; i++; best = max(best, cur); }
        else { cur--; j++; }
    }
    cout << best << endl;                                    // 3
    return 0;
}
```

## Dạng A3: Số điểm ít nhất "đâm xuyên" mọi đoạn (Stabbing / Minimum Arrows)

**Chiến lược**: sắp theo đầu mút **phải** tăng dần; đặt điểm tại đầu mút phải của đoạn đầu tiên chưa bị phủ; bỏ qua mọi đoạn có `đầu trái ≤ điểm`.
**Độ phức tạp**: O(n log n).

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n = 4;
    pair<int,int> a[] = {{1,3},{2,5},{4,6},{7,8}};          // (trái, phải)
    sort(a, a + n, [](pair<int,int> x, pair<int,int> y) { return x.second < y.second; });
    int diem = -1000000, dem = 0;
    for (int i = 0; i < n; i++)
        if (a[i].first > diem) { diem = a[i].second; dem++; cout << diem << " "; }
    cout << "\nSo diem: " << dem << endl;                    // 3 6 8 ; 3
    return 0;
}
```

## Dạng A4: Phủ đoạn [0, L] bằng ít đoạn nhất (Interval Covering)

**Chiến lược**: giữ `cur` = điểm đã phủ đến; trong các đoạn có `đầu trái ≤ cur`, chọn đoạn có `đầu phải` lớn nhất; cập nhật `cur`.
**Độ phức tạp**: O(n log n).

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n = 5, L = 10;
    pair<int,int> a[] = {{0,4},{3,7},{6,10},{2,5},{7,9}};
    sort(a, a + n);                                          // theo đầu trái
    int cur = 0, i = 0, dem = 0;
    while (cur < L) {
        int best = cur;
        while (i < n && a[i].first <= cur) best = max(best, a[i++].second);
        if (best == cur) { cout << "Khong phu duoc" << endl; return 0; }
        cur = best; dem++;
    }
    cout << dem << endl;                                     // 3
    return 0;
}
```

## Dạng A5: Lập lịch có hạn chót và lợi nhuận (Job Sequencing with Deadlines)

**Chiến lược**: sắp theo lợi nhuận giảm dần; mỗi việc (thời gian 1 đơn vị) đặt vào ô trống **muộn nhất** không vượt hạn chót; không còn ô thì bỏ.
**Tối ưu bằng DSU** để tìm ô trống: O(n log n) (do sắp xếp).

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Job { int id, deadline, profit; };
int cha[100];
int tim(int x) { return cha[x] == x ? x : cha[x] = tim(cha[x]); }     // ô trống ≤ x gần nhất (0 = hết)

int main() {
    Job j[] = {{1,2,100},{2,1,19},{3,2,27},{4,1,25},{5,3,15}};
    int n = 5, tong = 0;
    sort(j, j + n, [](Job a, Job b) { return a.profit > b.profit; });
    for (int i = 0; i <= 10; i++) cha[i] = i;
    for (int i = 0; i < n; i++) {
        int o = tim(min(j[i].deadline, 10));
        if (o > 0) { tong += j[i].profit; cha[o] = o - 1; cout << j[i].id << " "; }
    }
    cout << "\nTong: " << tong << endl;                              // 1 3 5 ; 142
    return 0;
}
```

## Dạng A6: Giảm tổng thời gian chờ – xử lý việc ngắn nhất trước (SPT)

**Chiến lược**: sắp thời gian xử lý **tăng dần**. Tổng thời gian chờ nhỏ nhất (đổi chỗ hai việc kề nhau ngược thứ tự luôn không tốt hơn).

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int t[] = {3, 1, 2, 7, 4}, n = 5;
    sort(t, t + n);
    long long cho = 0, tong = 0;
    for (int i = 0; i < n; i++) { tong += cho; cho += t[i]; }     // việc i chờ tổng thời gian các việc trước
    cout << tong << endl;                                          // 0+1+3+6+10 = 20
    return 0;
}
```

## Dạng A7: Giảm độ trễ lớn nhất – hạn chót sớm nhất trước (EDD)

**Chiến lược**: sắp theo **hạn chót** tăng dần, chạy liên tục không nghỉ. Độ trễ của việc = `max(0, hoàn thành - hạn)`.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Job { int t, d; };
int main() {
    Job j[] = {{3,6},{2,8},{1,9},{4,9},{3,14},{2,15}};
    int n = 6;
    sort(j, j + n, [](Job a, Job b) { return a.d < b.d; });
    int time = 0, maxTre = 0;
    for (int i = 0; i < n; i++) {
        time += j[i].t;
        maxTre = max(maxTre, time - j[i].d);
    }
    cout << maxTre << endl;                                        // 1
    return 0;
}
```

## Dạng A8: Công việc có thời gian xử lý và trọng số – sắp theo tỷ lệ (Weighted Completion Time)

Cực tiểu `Σ w_i · C_i` (C_i là thời điểm hoàn thành): sắp theo `t_i / w_i` **tăng dần** (hoặc `w_i / t_i` giảm dần). Dùng so sánh chéo `t_a * w_b < t_b * w_a` để tránh số thực.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Job { int t, w; };
int main() {
    Job j[] = {{3,1},{1,2},{2,4}};
    int n = 3;
    sort(j, j + n, [](Job a, Job b) { return (long long)a.t * b.w < (long long)b.t * a.w; });
    long long time = 0, tong = 0;
    for (int i = 0; i < n; i++) { time += j[i].t; tong += time * j[i].w; }
    cout << tong << endl;                                          // thứ tự (1,2),(2,4),(3,1): 1·2 + 3·4 + 6·1 = 20
    return 0;
}
```

---

# 3. NHÓM B – CHỌN THEO TỶ LỆ / MỆNH GIÁ

## Dạng B1: Cái túi phân số (Fractional Knapsack)

**Chiến lược**: sắp theo **đơn giá** `v/w` giảm dần; lấy nguyên đến khi hết chỗ, đồ cuối lấy một phần.
**Vì sao đúng**: đổi một phần đồ đơn giá thấp lấy đồ đơn giá cao không làm giá trị giảm. (**Cái túi 0/1 thì KHÔNG đúng** – xem mục 9.)

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Do { double w, v; };

int main() {
    Do d[] = {{10, 60}, {20, 100}, {30, 120}};
    int n = 3; double W = 50, tong = 0;
    sort(d, d + n, [](Do a, Do b) { return a.v / a.w > b.v / b.w; });
    for (int i = 0; i < n && W > 0; i++) {
        double lay = min(W, d[i].w);
        tong += lay * d[i].v / d[i].w;
        W -= lay;
    }
    cout << tong << endl;                                          // 240
    return 0;
}
```

## Dạng B2: Đổi tiền với hệ mệnh giá "chuẩn" (canonical coin system)

**Chiến lược**: lấy mệnh giá lớn nhất ≤ số tiền còn lại, lặp lại.
**Chỉ đúng với một số hệ** (1, 5, 10, 25, 50...; 1, 2, 5, 10, 20, 50, 100...). Hệ bất kỳ → dùng QHĐ.

```cpp
#include <iostream>
using namespace std;

int main() {
    int menhgia[] = {500, 200, 100, 50, 20, 10, 5, 2, 1}, k = 9;
    int S = 289, dem = 0;
    for (int i = 0; i < k; i++) {
        int so = S / menhgia[i];
        if (so) cout << so << " x " << menhgia[i] << endl;
        dem += so; S %= menhgia[i];
    }
    cout << "Tong so to: " << dem << endl;                         // 7
    return 0;
}
```

## Dạng B3: Phân số Ai Cập (Egyptian Fraction)

**Chiến lược**: luôn lấy phân số đơn vị lớn nhất không vượt quá phần còn lại: `1/⌈den/num⌉`.

```cpp
#include <iostream>
using namespace std;
typedef long long ll;

int main() {
    ll num = 6, den = 14;                                          // 6/14
    while (num > 0) {
        ll d = (den + num - 1) / num;                              // ⌈den/num⌉
        cout << "1/" << d << " ";
        num = num * d - den;
        den = den * d;
    }
    cout << endl;                                                  // 1/3 1/11 1/231
    return 0;
}
```

## Dạng B4: Chọn phần tử lớn nhất sau K lần đổi dấu / K thao tác

**Chiến lược**: sắp tăng dần; đổi dấu các số âm nhỏ nhất trước; nếu còn lẻ lần thì đổi dấu số có trị tuyệt đối nhỏ nhất.

```cpp
#include <iostream>
#include <algorithm>
#include <cstdlib>
using namespace std;

int main() {
    int a[] = {2, -3, -1, 5, -4}, n = 5, k = 2;
    sort(a, a + n);
    for (int i = 0; i < n && k > 0 && a[i] < 0; i++) { a[i] = -a[i]; k--; }
    int tong = 0, mn = 1 << 30;
    for (int i = 0; i < n; i++) { tong += a[i]; mn = min(mn, abs(a[i])); }
    if (k % 2) tong -= 2 * mn;                                     // còn lẻ lần: đổi dấu số nhỏ nhất
    cout << tong << endl;                                          // 13
    return 0;
}
```

---

# 4. NHÓM C – GHÉP CẶP BẰNG SẮP XẾP VÀ HAI CON TRỎ

## Dạng C1: Phát kẹo cho trẻ (Assign Cookies)

**Chiến lược**: sắp cả hai mảng; với mỗi chiếc bánh nhỏ nhất, đưa cho đứa trẻ ít đòi hỏi nhất còn chưa có bánh nếu đủ.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int g[] = {1, 2, 3}, s[] = {1, 1}, n = 3, m = 2;               // g: mức đòi hỏi, s: kích thước bánh
    sort(g, g + n); sort(s, s + m);
    int i = 0, j = 0;
    while (i < n && j < m) { if (s[j] >= g[i]) i++; j++; }
    cout << i << endl;                                             // 1
    return 0;
}
```

## Dạng C2: Chở người qua sông bằng thuyền (Boats to Save People)

Mỗi thuyền chở tối đa 2 người, tải trọng ≤ `limit`. **Chiến lược**: ghép người nặng nhất với người nhẹ nhất nếu được.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int w[] = {3, 2, 2, 1}, n = 4, limit = 3;
    sort(w, w + n);
    int i = 0, j = n - 1, thuyen = 0;
    while (i <= j) {
        if (w[i] + w[j] <= limit) i++;
        j--; thuyen++;
    }
    cout << thuyen << endl;                                        // 3
    return 0;
}
```

## Dạng C3: Ghép hai dãy để tổng chênh lệch nhỏ nhất / tổng tích lớn nhất (bất đẳng thức hoán vị)

- **Min Σ|a_i − b_i|**: sắp cả hai tăng dần rồi ghép theo thứ tự.
- **Max Σ a_i·b_i**: sắp cả hai cùng chiều. **Min Σ a_i·b_i**: sắp một tăng, một giảm.

```cpp
#include <iostream>
#include <algorithm>
#include <cstdlib>
using namespace std;

int main() {
    int a[] = {4, 1, 8, 7}, b[] = {2, 3, 6, 5}, n = 4;
    sort(a, a + n); sort(b, b + n);
    int tongLech = 0, tichMax = 0;
    for (int i = 0; i < n; i++) { tongLech += abs(a[i] - b[i]); tichMax += a[i] * b[i]; }
    cout << tongLech << " " << tichMax << endl;                    // 6 ; 1*2+4*3+7*5+8*6 = 97
    return 0;
}
```

---

# 5. NHÓM D – THAM LAM VỚI HÀNG ĐỢI ƯU TIÊN (HEAP)

## Dạng D1: Nối dây với chi phí nhỏ nhất (Connect Ropes / Optimal Merge Pattern)

**Chiến lược**: lần lượt lấy hai đoạn ngắn nhất nối lại; chi phí mỗi lần = tổng hai độ dài.
**Độ phức tạp**: O(n log n).

```cpp
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int x : {4, 3, 2, 6}) pq.push(x);
    int tong = 0;
    while (pq.size() > 1) {
        int a = pq.top(); pq.pop();
        int b = pq.top(); pq.pop();
        tong += a + b; pq.push(a + b);
    }
    cout << tong << endl;                                          // 29
    return 0;
}
```

## Dạng D2: Mã hoá Huffman

**Chiến lược**: lặp lấy hai nút có tần suất nhỏ nhất, gộp thành nút cha có tần suất bằng tổng. Mã của ký tự = đường đi từ gốc (trái `0`, phải `1`). Mã **prefix-free**, tổng độ dài mã có trọng số nhỏ nhất.

```cpp
#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

struct Node {
    char ch; int f; Node *l, *r;
    Node(char c, int f_) : ch(c), f(f_), l(NULL), r(NULL) {}
};
struct Cmp { bool operator()(Node *a, Node *b) { return a->f > b->f; } };

void duyet(Node *p, string ma) {
    if (!p) return;
    if (!p->l && !p->r) { cout << p->ch << ": " << ma << endl; return; }
    duyet(p->l, ma + "0");
    duyet(p->r, ma + "1");
}
int main() {
    char c[] = {'a', 'b', 'c', 'd', 'e', 'f'};
    int f[] = {5, 9, 12, 13, 16, 45};
    priority_queue<Node *, vector<Node *>, Cmp> pq;
    for (int i = 0; i < 6; i++) pq.push(new Node(c[i], f[i]));
    int tongChiPhi = 0;
    while (pq.size() > 1) {
        Node *a = pq.top(); pq.pop();
        Node *b = pq.top(); pq.pop();
        Node *p = new Node('#', a->f + b->f);
        p->l = a; p->r = b;
        tongChiPhi += p->f;
        pq.push(p);
    }
    duyet(pq.top(), "");
    cout << "Tong: " << tongChiPhi << endl;                        // 224
    return 0;
}
```

## Dạng D3: Ít lần đổ xăng nhất để đến đích (Minimum Refueling Stops)

**Chiến lược**: đi cho đến khi hết xăng; mỗi khi qua trạm, **đưa lượng xăng của trạm vào max-heap** (chưa đổ); khi không đi tiếp được thì "đổ lùi" ở trạm có nhiều xăng nhất đã đi qua.

```cpp
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    int target = 100, xang = 10;
    vector<pair<int,int>> tram = {{10,60},{20,30},{30,30},{60,40}};   // (vị trí, lượng xăng)
    tram.push_back({target, 0});
    priority_queue<int> pq;
    int dem = 0, vitri = 0;
    for (auto &t : tram) {
        xang -= t.first - vitri; vitri = t.first;
        while (xang < 0 && !pq.empty()) { xang += pq.top(); pq.pop(); dem++; }
        if (xang < 0) { cout << -1 << endl; return 0; }
        pq.push(t.second);
    }
    cout << dem << endl;                                           // 2
    return 0;
}
```

## Dạng D4: Chọn việc có hạn chót, thời gian khác nhau để làm nhiều việc nhất (Course Schedule III)

**Chiến lược**: sắp theo hạn chót; thêm việc vào; nếu tổng thời gian vượt hạn chót thì **bỏ việc dài nhất** (max-heap).

```cpp
#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<pair<int,int>> v = {{100,200},{200,1300},{1000,1250},{2000,3200}};   // (thời gian, hạn chót)
    sort(v.begin(), v.end(), [](pair<int,int> a, pair<int,int> b) { return a.second < b.second; });
    priority_queue<int> pq; int time = 0;
    for (auto &x : v) {
        time += x.first; pq.push(x.first);
        if (time > x.second) { time -= pq.top(); pq.pop(); }
    }
    cout << pq.size() << endl;                                     // 3
    return 0;
}
```

---

# 6. NHÓM E – SỐ VÀ XÂU

## Dạng E1: Ghép các số thành số lớn nhất

**Chiến lược**: sắp theo so sánh `a + b > b + a` (xâu). Ví dụ `9`, `34`, `3`: `"34"+"3"` < `"3"+"34"` → `3` đứng trước `34`.

```cpp
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>
using namespace std;

int main() {
    vector<string> a = {"3", "30", "34", "5", "9"};
    sort(a.begin(), a.end(), [](const string &x, const string &y) { return x + y > y + x; });
    string kq;
    for (auto &s : a) kq += s;
    if (kq[0] == '0') kq = "0";
    cout << kq << endl;                                            // 9534330
    return 0;
}
```

## Dạng E2: Xoá K chữ số để số còn lại nhỏ nhất (Remove K Digits)

**Chiến lược**: duyệt từng chữ số; chừng nào chữ số trên đỉnh stack **lớn hơn** chữ số hiện tại và còn được xoá → pop. Stack đơn điệu, O(n).

```cpp
#include <iostream>
#include <string>
using namespace std;

int main() {
    string s = "1432219", st; int k = 3;
    for (char c : s) {
        while (k > 0 && !st.empty() && st.back() > c) { st.pop_back(); k--; }
        st.push_back(c);
    }
    while (k-- > 0) st.pop_back();                                 // còn dư: xoá từ cuối
    size_t p = st.find_first_not_of('0');
    st = (p == string::npos) ? "0" : st.substr(p);
    cout << st << endl;                                            // 1219
    return 0;
}
```

## Dạng E3: Số lớn nhất/nhỏ nhất từ các chữ số (đổi tối đa một cặp)

**Chiến lược**: tìm chữ số đầu tiên (từ trái) mà bên phải có chữ số **lớn hơn**; đổi chỗ với chữ số **lớn nhất xuất hiện cuối cùng** bên phải.

```cpp
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    string s = "2736";
    int n = s.size(), last[10];
    for (int d = 0; d < 10; d++) last[d] = -1;
    for (int i = 0; i < n; i++) last[s[i] - '0'] = i;
    for (int i = 0; i < n; i++)
        for (int d = 9; d > s[i] - '0'; d--)
            if (last[d] > i) { swap(s[i], s[last[d]]); cout << s << endl; return 0; }   // 7236
    cout << s << endl;
    return 0;
}
```

---

# 7. NHÓM F – MẢNG SỐ VÀ BÀI TOÁN ĐƯỜNG ĐI

## Dạng F1: Mua bán cổ phiếu nhiều lần (Best Time to Buy and Sell Stock II)

**Chiến lược**: cộng mọi khoảng tăng giữa hai ngày liên tiếp.

```cpp
#include <iostream>
using namespace std;

int main() {
    int p[] = {7, 1, 5, 3, 6, 4}, n = 6, loi = 0;
    for (int i = 1; i < n; i++) if (p[i] > p[i - 1]) loi += p[i] - p[i - 1];
    cout << loi << endl;                                           // 7
    return 0;
}
```

## Dạng F2: Trò chơi nhảy (Jump Game I và II)

- **Có đến được cuối không**: duy trì `xaNhat` đến được.
- **Ít bước nhảy nhất**: BFS ngầm theo "tầng" – khi hết tầm hiện tại thì tăng số bước.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a[] = {2, 3, 1, 1, 4}, n = 5;
    // I: đến được không?
    int xa = 0; bool duoc = true;
    for (int i = 0; i < n; i++) {
        if (i > xa) { duoc = false; break; }
        xa = max(xa, i + a[i]);
    }
    // II: ít bước nhất
    int buoc = 0, cuoiTang = 0, xaNhat = 0;
    for (int i = 0; i < n - 1; i++) {
        xaNhat = max(xaNhat, i + a[i]);
        if (i == cuoiTang) { buoc++; cuoiTang = xaNhat; }
    }
    cout << duoc << " " << buoc << endl;                           // 1 2
    return 0;
}
```

## Dạng F3: Trạm xăng vòng tròn (Gas Station)

**Chiến lược**: nếu tổng `gas ≥ tổng cost` thì tồn tại đáp án. Duyệt, khi tích luỹ `gas − cost` âm thì điểm bắt đầu phải **sau** vị trí đó.

```cpp
#include <iostream>
using namespace std;

int main() {
    int gas[] = {1, 2, 3, 4, 5}, cost[] = {3, 4, 5, 1, 2}, n = 5;
    int tong = 0, cur = 0, bd = 0;
    for (int i = 0; i < n; i++) {
        tong += gas[i] - cost[i]; cur += gas[i] - cost[i];
        if (cur < 0) { bd = i + 1; cur = 0; }
    }
    cout << (tong >= 0 ? bd : -1) << endl;                         // 3
    return 0;
}
```

## Dạng F4: Dãy con liên tiếp có tổng lớn nhất (Kadane – tham lam trên tổng tích luỹ)

Nếu tổng hiện tại âm thì bỏ, bắt đầu lại từ phần tử hiện tại.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4}, n = 9;
    int cur = a[0], best = a[0];
    for (int i = 1; i < n; i++) { cur = max(a[i], cur + a[i]); best = max(best, cur); }
    cout << best << endl;                                          // 6
    return 0;
}
```

## Dạng F5: Chia kẹo / xếp hạng (Candy) – hai lượt quét

Mỗi trẻ ≥ 1 kẹo; trẻ điểm cao hơn **hàng xóm** phải có kẹo nhiều hơn. **Chiến lược**: quét trái→phải rồi phải→trái, lấy max.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int r[] = {1, 0, 2}, n = 3, k[10];
    for (int i = 0; i < n; i++) k[i] = 1;
    for (int i = 1; i < n; i++) if (r[i] > r[i - 1]) k[i] = k[i - 1] + 1;
    for (int i = n - 2; i >= 0; i--) if (r[i] > r[i + 1]) k[i] = max(k[i], k[i + 1] + 1);
    int tong = 0; for (int i = 0; i < n; i++) tong += k[i];
    cout << tong << endl;                                          // 5
    return 0;
}
```

---

# 8. NHÓM G – ĐỒ THỊ

Ba thuật toán kinh điển trên đồ thị đều là tham lam (chi tiết, đầy đủ nằm ở mục đồ thị của tài liệu DSA).

## Dạng G1: Cây khung nhỏ nhất – Kruskal (tham lam theo cạnh)

**Chiến lược**: sắp cạnh tăng dần; thêm cạnh nếu không tạo chu trình (DSU). O(E log E).

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Canh { int u, v, w; };
int cha[100];
int tim(int x) { return cha[x] == x ? x : cha[x] = tim(cha[x]); }

int main() {
    int n = 5;
    vector<Canh> e = {{1,2,1},{1,3,4},{2,3,2},{2,4,5},{3,4,3},{4,5,7},{3,5,6}};
    for (int i = 1; i <= n; i++) cha[i] = i;
    sort(e.begin(), e.end(), [](Canh a, Canh b) { return a.w < b.w; });
    int tong = 0;
    for (auto &c : e) {
        int a = tim(c.u), b = tim(c.v);
        if (a != b) { cha[b] = a; tong += c.w; }
    }
    cout << tong << endl;                                          // 12
    return 0;
}
```

## Dạng G2: Cây khung nhỏ nhất – Prim (tham lam theo đỉnh)

**Chiến lược**: từ một đỉnh, luôn thêm cạnh nhẹ nhất nối cây hiện tại với đỉnh ngoài cây. O(E log V).

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int,int> pii;
vector<pii> ke[100];

int main() {
    int n = 5;
    int e[][3] = {{1,2,1},{1,3,4},{2,3,2},{2,4,5},{3,4,3},{4,5,7},{3,5,6}};
    for (auto &c : e) { ke[c[0]].push_back({c[2], c[1]}); ke[c[1]].push_back({c[2], c[0]}); }
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    vector<bool> chon(n + 1, false);
    pq.push({0, 1});
    int tong = 0;
    while (!pq.empty()) {
        auto [w, u] = pq.top(); pq.pop();
        if (chon[u]) continue;
        chon[u] = true; tong += w;
        for (auto [wv, v] : ke[u]) if (!chon[v]) pq.push({wv, v});
    }
    cout << tong << endl;                                          // 12
    return 0;
}
```

## Dạng G3: Đường đi ngắn nhất – Dijkstra (trọng số không âm)

**Chiến lược**: luôn cố định đỉnh chưa cố định có khoảng cách nhỏ nhất. **Sai** khi có cạnh âm.

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

typedef pair<int,int> pii;
vector<pii> ke[100];

int main() {
    int n = 5;
    int e[][3] = {{1,2,10},{1,3,3},{3,2,4},{2,4,2},{3,4,8},{4,5,5}};
    for (auto &c : e) { ke[c[0]].push_back({c[1], c[2]}); ke[c[1]].push_back({c[0], c[2]}); }
    vector<int> d(n + 1, 1e9);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    d[1] = 0; pq.push({0, 1});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du > d[u]) continue;
        for (auto [v, w] : ke[u]) if (d[u] + w < d[v]) { d[v] = d[u] + w; pq.push({d[v], v}); }
    }
    for (int u = 1; u <= n; u++) cout << d[u] << " ";              // 0 7 3 9 14
    cout << endl;
    return 0;
}
```

---

# 9. KHI THAM LAM SAI – PHẢN VÍ DỤ

Đây là phần quan trọng để dạy sinh viên: **mỗi chiến lược "nghe có vẻ hợp lý" cần được kiểm chứng**.

| Bài toán | Chiến lược sai | Phản ví dụ | Cách đúng |
|---|---|---|---|
| Chọn hoạt động | sắp theo thời gian **bắt đầu** | (0,10), (1,2), (3,4): chọn (0,10) được 1; tối ưu 2 | sắp theo thời gian **kết thúc** |
| Chọn hoạt động | chọn hoạt động **ngắn nhất** | (0,5), (4,6), (5,10) → chọn (4,6) chặn cả hai, được 1; tối ưu 2 | sắp theo kết thúc |
| Đổi tiền | luôn lấy mệnh giá lớn nhất | mệnh giá {1,3,4}, S = 6: tham lam 4+1+1 (3 tờ), tối ưu 3+3 (2 tờ) | QHĐ |
| Cái túi 0/1 | theo đơn giá `v/w` | (w,v) = (10,60), (20,100), (30,120), W = 50: tham lam 160, tối ưu 220 | QHĐ / nhánh cận |
| Đường đi ngắn nhất | luôn đi cạnh rẻ nhất tại mỗi đỉnh | cạnh rẻ dẫn vào ngõ cụt đắt | Dijkstra (tham lam đúng là *cố định đỉnh*, không phải *đi cạnh rẻ nhất*) |
| Tô màu đồ thị | tô màu nhỏ nhất hợp lệ theo thứ tự đỉnh | cho số màu lớn hơn sắc số tuỳ thứ tự đỉnh | quay lui/nhánh cận |
| TSP | đi đến thành phố gần nhất | thường cho đường đi dài hơn nhiều so với tối ưu | nhánh cận / QHĐ bitmask |

**Code minh hoạ hai phản ví dụ kinh điển (so với QHĐ):**

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    // 1) Đổi tiền: hệ {4, 3, 1}, S = 6
    int c[] = {4, 3, 1}, k = 3, S = 6;
    int thamLam = 0, r = S;
    for (int i = 0; i < k; i++) { thamLam += r / c[i]; r %= c[i]; }
    int F[100]; F[0] = 0;
    for (int s = 1; s <= S; s++) {
        F[s] = 1e9;
        for (int i = 0; i < k; i++) if (s >= c[i]) F[s] = min(F[s], F[s - c[i]] + 1);
    }
    cout << "Doi tien: tham lam = " << thamLam << ", toi uu = " << F[S] << endl;    // 3 va 2

    // 2) Cái túi 0/1: sắp theo đơn giá giảm dần
    int w[] = {10, 20, 30}, v[] = {60, 100, 120}, n = 3, W = 50;
    int cW = 0, cV = 0;
    for (int i = 0; i < n; i++) if (cW + w[i] <= W) { cW += w[i]; cV += v[i]; }     // đã sắp sẵn theo v/w
    int G[100] = {};
    for (int i = 0; i < n; i++)
        for (int x = W; x >= w[i]; x--) G[x] = max(G[x], G[x - w[i]] + v[i]);
    cout << "Cai tui 0/1: tham lam = " << cV << ", toi uu = " << G[W] << endl;      // 160 va 220
    return 0;
}
```

---

# 10. BẢNG NHẬN DẠNG ĐỀ BÀI

| Dấu hiệu trong đề | Chiến lược / thuật toán | Dạng |
|---|---|---|
| "Chọn nhiều nhất các việc/đoạn không giao nhau" | sắp theo **kết thúc** | A1 |
| "Cần ít phòng / ít máy / ít sân ga nhất" | sắp theo bắt đầu + min-heap kết thúc | A2 |
| "Ít điểm/mũi tên để chạm mọi đoạn" | sắp theo đầu mút **phải** | A3 |
| "Ít đoạn nhất để phủ kín [0, L]" | sắp theo đầu trái, chọn đầu phải xa nhất | A4 |
| "Mỗi việc có hạn chót và lợi nhuận" | sắp theo lợi nhuận + ô trống muộn nhất (DSU) | A5 |
| "Tổng thời gian chờ nhỏ nhất" | việc ngắn trước (SPT) | A6 |
| "Độ trễ lớn nhất nhỏ nhất" | hạn chót sớm trước (EDD) | A7 |
| "Tổng có trọng số của thời điểm hoàn thành nhỏ nhất" | sắp theo `t/w` | A8 |
| "Đồ vật **chia nhỏ được**" | sắp theo đơn giá | B1 |
| "Đổi tiền, mệnh giá chuẩn (1,5,10...)" | mệnh giá lớn nhất trước | B2 |
| "Ghép cặp tối ưu hai dãy" | sắp cả hai + hai con trỏ | C1–C3 |
| "Gộp/nối nhiều lần, chi phí = tổng" | lấy hai nhỏ nhất (min-heap) | D1, D2 |
| "Tối thiểu số lần nạp/đổi, mỗi lần chọn phương án tốt nhất đã qua" | max-heap "đổ lùi" | D3, D4 |
| "Số lớn nhất/nhỏ nhất bằng ghép, xoá, đổi chữ số" | so sánh tuỳ biến / stack đơn điệu | E1–E3 |
| "Cực đại hoá tổng các khoảng tăng", "đến được cuối" | quét một lượt, giữ giá trị tốt nhất | F1–F4 |
| "Nối mọi đỉnh với chi phí nhỏ nhất" | Kruskal / Prim | G1, G2 |
| "Đường ngắn nhất, trọng số không âm" | Dijkstra | G3 |
| Có "phản ví dụ" hoặc cần đếm mọi cách | **không** tham lam → QHĐ / quay lui | mục 9 |

**Quy trình giải một bài tham lam**
1. Đoán tiêu chí sắp xếp (thử: kết thúc, bắt đầu, độ dài, đơn giá, hạn chót...).
2. **Tìm phản ví dụ** với 3–4 phần tử. Có phản ví dụ → loại tiêu chí.
3. Chứng minh bằng đổi chỗ / luôn dẫn trước.
4. Cài đặt: sắp xếp + một lượt duyệt (hoặc heap).
5. Kiểm tra với trình vét cạn trên dữ liệu ngẫu nhiên nhỏ.

---

# 11. LỖI SINH VIÊN HAY MẮC

1. **Dùng tham lam khi chưa chứng minh/kiểm tra**: đổi tiền với hệ bất kỳ, cái túi 0/1 theo đơn giá, "đi cạnh rẻ nhất" cho đường đi ngắn nhất.
2. **Sắp sai tiêu chí**: chọn hoạt động phải sắp theo thời gian *kết thúc*, không phải bắt đầu; stabbing phải sắp theo đầu mút *phải*.
3. **Comparator sai**: dùng `<=` (vi phạm strict weak ordering → `sort` có thể crash); so sánh phân số bằng số thực (mất độ chính xác) thay vì nhân chéo.
4. **Điều kiện ghép hoạt động**: dùng `s > last` thay vì `s >= last` (hai hoạt động chạm đầu mút vẫn hợp lệ nếu đề cho phép) – đọc kỹ đề.
5. **Tràn số** khi nhân chéo (`t * w`) hoặc cộng tổng lớn: dùng `long long`.
6. **Quên reset** biến tích luỹ (`cur`, `tong`, `last`) giữa các test.
7. **Cái túi phân số**: chia cho `w = 0`; lấy quá phần còn lại (`min(W, d[i].w)`).
8. **Job Sequencing**: tìm ô trống bằng vòng lặp O(n) mỗi việc → O(n²); dùng DSU. Hoặc đặt việc vào ô **sớm nhất** thay vì **muộn nhất** → chiếm chỗ của việc khác.
9. **Huffman**: dùng `priority_queue` mặc định (max-heap) thay vì min-heap; quên giải phóng bộ nhớ nút (với bài lớn).
10. **Xoá K chữ số**: quên (a) xoá tiếp ở cuối khi `k` còn dư, (b) bỏ các số 0 đầu, (c) kết quả rỗng phải là `"0"`.
11. **Ghép số lớn nhất**: so sánh từng xâu theo thứ tự từ điển thay vì `a + b > b + a`; kết quả toàn số 0 phải in `"0"`.
12. **Heap và tham lam "đổ lùi"**: nhầm min-heap và max-heap (cần max-heap để lấy trạm nhiều xăng nhất).
13. **Dijkstra**: dùng với trọng số âm; không bỏ qua bản ghi cũ (`if (du > d[u]) continue`).
14. Nhầm **tham lam** với **QHĐ**: bài có hai chiều lựa chọn lệ thuộc nhau, đếm số cách, "có thể chọn hoặc không chọn" từng phần tử với ràng buộc dung lượng → thường là QHĐ.

---

## Tài liệu tham khảo

- Nguyễn Duy Phương, Nguyễn Mạnh Sơn. *Bài giảng Cấu trúc dữ liệu và giải thuật*, mục 2.4 (Thuật toán tham lam). Học viện Công nghệ Bưu chính Viễn thông, 2020.
- Cormen, Leiserson, Rivest, Stein. *Introduction to Algorithms*, chương Greedy Algorithms.
- Kleinberg, Tardos. *Algorithm Design*, chương Greedy Algorithms.
