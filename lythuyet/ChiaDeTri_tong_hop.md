# TỔNG HỢP CÁC DẠNG BÀI CHIA ĐỂ TRỊ (DIVIDE AND CONQUER) – C++

> Mỗi dạng gồm: **nhận dạng → ý tưởng → độ phức tạp → code mẫu C++ hoàn chỉnh**.
> Mỗi đoạn code là một chương trình độc lập, đã biên dịch thử với `g++ -std=c++17 -Wall -Wextra`.

## Mục lục

1. [Nguyên lý, khung chung, định lý Master](#1-nguyên-lý-khung-chung-định-lý-master)
2. [Nhóm A – Giảm một nửa rồi chỉ giải một nửa (tìm kiếm, luỹ thừa)](#2-nhóm-a--giảm-một-nửa-chỉ-giải-một-nửa)
3. [Nhóm B – Chia đôi, giải cả hai, trộn kết quả](#3-nhóm-b--chia-đôi-giải-cả-hai-trộn-kết-quả)
4. [Nhóm C – Chia để trị trên cấu trúc đặc biệt (cây, biểu thức, lưới)](#4-nhóm-c--chia-để-trị-trên-cấu-trúc-đặc-biệt)
5. [Nhóm D – Chia để trị trong tối ưu hoá quy hoạch động](#5-nhóm-d--tối-ưu-quy-hoạch-động-bằng-chia-để-trị)
6. [Bảng nhận dạng đề bài](#6-bảng-nhận-dạng-đề-bài)
7. [Lỗi sinh viên hay mắc](#7-lỗi-sinh-viên-hay-mắc)

---

# 1. NGUYÊN LÝ, KHUNG CHUNG, ĐỊNH LÝ MASTER

## 1.1 Ba bước

1. **Chia (Divide)**: tách bài toán kích thước `n` thành `a` bài con **độc lập**, mỗi bài kích thước ≈ `n/b`.
2. **Trị (Conquer)**: giải từng bài con bằng đệ quy; khi đủ nhỏ (**trường hợp cơ sở**) thì giải trực tiếp.
3. **Gộp (Combine)**: ghép lời giải các bài con thành lời giải bài gốc, chi phí `f(n)`.

Phương trình truy hồi: **T(n) = a·T(n/b) + f(n)**.

## 1.2 Định lý Master (dạng rút gọn, `f(n) = Θ(n^d)`)

| So sánh `a` với `b^d` | Kết quả | Ví dụ |
|---|---|---|
| `a < b^d` | `T(n) = Θ(n^d)` | `T(n)=2T(n/4)+n` → `Θ(n)` |
| `a = b^d` | `T(n) = Θ(n^d · log n)` | **Merge sort**: `2T(n/2)+n` → `Θ(n log n)` |
| `a > b^d` | `T(n) = Θ(n^(log_b a))` | **Karatsuba**: `3T(n/2)+n` → `Θ(n^1.585)` |

Một số truy hồi quen thuộc:

| Truy hồi | Độ phức tạp | Bài |
|---|---|---|
| `T(n) = T(n/2) + O(1)` | `O(log n)` | tìm kiếm nhị phân, luỹ thừa nhanh |
| `T(n) = T(n/2) + O(n)` | `O(n)` | quickselect (trung bình) |
| `T(n) = 2T(n/2) + O(1)` | `O(n)` | max/min bằng chia đôi |
| `T(n) = 2T(n/2) + O(n)` | `O(n log n)` | merge sort, đếm nghịch thế, max subarray, closest pair (bản tối ưu) |
| `T(n) = 3T(n/2) + O(n)` | `O(n^1.585)` | Karatsuba |
| `T(n) = 2T(n−1) + O(1)` | `O(2^n)` | Tháp Hà Nội (**không** phải chia để trị "tốt" – chia không giảm nhanh) |

## 1.3 Khi nào dùng, khác gì quy hoạch động

- Bài con **độc lập, không trùng lặp** → chia để trị. Nếu bài con **chồng lấn** (gọi lại cùng tham số nhiều lần, ví dụ Fibonacci đệ quy) → quy hoạch động / ghi nhớ.
- Khung đệ quy luôn có **điều kiện dừng**; phần **gộp** quyết định độ phức tạp và độ khó của bài.

## 1.4 Khung mẫu và ví dụ nhỏ nhất: max/min bằng chia đôi

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

// Khung chung:
//   solve(l, r):
//       if (l == r) return giaiTrucTiep(l);        // cơ sở
//       m = (l + r) / 2;                            // CHIA
//       L = solve(l, m); R = solve(m + 1, r);       // TRỊ
//       return gop(L, R);                           // GỘP

int maxDQ(int a[], int l, int r) {
    if (l == r) return a[l];
    int m = (l + r) / 2;
    return max(maxDQ(a, l, m), maxDQ(a, m + 1, r));
}
int minDQ(int a[], int l, int r) {
    if (l == r) return a[l];
    int m = (l + r) / 2;
    return min(minDQ(a, l, m), minDQ(a, m + 1, r));
}
int main() {
    int a[] = {3, 9, 2, 7, 5, 1, 8};
    cout << maxDQ(a, 0, 6) << " " << minDQ(a, 0, 6) << endl;      // 9 1
    return 0;
}
```
> Lưu ý: dùng `m = l + (r - l) / 2` nếu `l + r` có thể tràn `int`.

---

# 2. NHÓM A – GIẢM MỘT NỬA, CHỈ GIẢI MỘT NỬA

Mỗi bước loại bỏ một nửa không gian tìm kiếm → `O(log n)`. (Thực chất là "giảm để trị".)

## Dạng 2.1: Tìm kiếm nhị phân và các biến thể (lower_bound, upper_bound, đếm)

- Mảng **đã sắp xếp**. Với lặp: giữ khoảng `[lo, hi)`.
- `lower_bound(x)`: vị trí đầu tiên có `a[i] ≥ x`. `upper_bound(x)`: vị trí đầu tiên có `a[i] > x`.
- Số lần xuất hiện của `x` = `upper − lower`.

```cpp
#include <iostream>
using namespace std;

int timDeQuy(int a[], int l, int r, int x) {                  // đệ quy, [l, r]
    if (l > r) return -1;
    int m = l + (r - l) / 2;
    if (a[m] == x) return m;
    return a[m] < x ? timDeQuy(a, m + 1, r, x) : timDeQuy(a, l, m - 1, x);
}
int lowerB(int a[], int n, int x) {                            // [lo, hi)
    int lo = 0, hi = n;
    while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] >= x) hi = m; else lo = m + 1; }
    return lo;
}
int upperB(int a[], int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) { int m = lo + (hi - lo) / 2; if (a[m] > x) hi = m; else lo = m + 1; }
    return lo;
}
int main() {
    int a[] = {1, 3, 5, 5, 5, 7, 9}, n = 7;
    cout << timDeQuy(a, 0, n - 1, 7) << " " << timDeQuy(a, 0, n - 1, 4) << endl;   // 5 -1
    cout << lowerB(a, n, 5) << " " << upperB(a, n, 5) << " " << upperB(a, n, 5) - lowerB(a, n, 5) << endl;   // 2 5 3
    return 0;
}
```

## Dạng 2.2: Luỹ thừa nhanh và Fibonacci bằng nhân ma trận

- `a^n = (a^(n/2))²` (nhân thêm `a` nếu `n` lẻ). `O(log n)` thay vì `O(n)`.
- Fibonacci: `[[1,1],[1,0]]^n` → `F(n)`; `O(log n)` với phép nhân ma trận 2×2.

```cpp
#include <iostream>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;

ll luyThua(ll a, ll n, ll m) {
    if (n == 0) return 1 % m;
    ll h = luyThua(a, n / 2, m);                 // CHỈ GỌI MỘT LẦN, lưu vào biến
    h = h * h % m;
    return n % 2 ? h * (a % m) % m : h;
}
struct Mat { ll a[2][2]; };
Mat nhan(const Mat &x, const Mat &y) {
    Mat r = {{{0, 0}, {0, 0}}};
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            for (int k = 0; k < 2; k++) r.a[i][j] = (r.a[i][j] + x.a[i][k] * y.a[k][j]) % MOD;
    return r;
}
Mat luyThuaMat(Mat x, ll n) {
    if (n == 1) return x;
    Mat h = luyThuaMat(x, n / 2);
    h = nhan(h, h);
    return n % 2 ? nhan(h, x) : h;
}
ll fib(ll n) {
    if (n == 0) return 0;
    Mat f = {{{1, 1}, {1, 0}}};
    return luyThuaMat(f, n).a[0][1];
}
int main() {
    cout << luyThua(2, 10, 1000000) << " " << luyThua(3, 200, MOD) << endl;   // 1024 136318165
    cout << fib(10) << " " << fib(100) << " " << fib(1000000000000000000LL) << endl;   // 55 687995182 209783453
    return 0;
}
```
> Sai kinh điển: viết `luyThua(a, n/2) * luyThua(a, n/2)` → gọi **hai** lần → quay về `O(n)`.

## Dạng 2.3: Tìm kiếm nhị phân trên đáp án (parametric search)

**Nhận dạng**: "cực tiểu hoá giá trị lớn nhất" / "cực đại hoá giá trị nhỏ nhất", và có thể kiểm tra **"đáp án = X có khả thi không?"** theo kiểu **đơn điệu** (X khả thi ⇒ mọi X' lớn hơn cũng khả thi). Tìm nhị phân `X` nhỏ nhất khả thi: `O(log(khoảng đáp án) · chi phí kiểm tra)`.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

// (a) Chia mảng thành m đoạn liên tiếp sao cho tổng đoạn lớn nhất là nhỏ nhất
bool chiaDuoc(const vector<int> &a, int m, ll gioiHan) {
    int dem = 1; ll cur = 0;
    for (int x : a) {
        if (cur + x > gioiHan) { dem++; cur = 0; }
        cur += x;
    }
    return dem <= m;
}
ll chiaMang(const vector<int> &a, int m) {
    ll lo = *max_element(a.begin(), a.end()), hi = 0;
    for (int x : a) hi += x;
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (chiaDuoc(a, m, mid)) hi = mid; else lo = mid + 1;
    }
    return lo;
}
// (b) Tốc độ ăn chuối nhỏ nhất để ăn hết trong h giờ
bool anDuoc(const vector<int> &p, int h, ll v) {
    ll gio = 0;
    for (int x : p) gio += (x + v - 1) / v;
    return gio <= h;
}
// (c) Căn bậc hai nguyên
ll canNguyen(ll x) {
    ll lo = 0, hi = 3000000000LL;                 // tìm số lớn nhất có mid*mid <= x
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid - 1;
    }
    return lo;
}
int main() {
    cout << chiaMang({7, 2, 5, 10, 8}, 2) << endl;               // 18
    vector<int> p = {3, 6, 7, 11}; int h = 8;
    ll lo = 1, hi = *max_element(p.begin(), p.end());
    while (lo < hi) { ll mid = (lo + hi) / 2; if (anDuoc(p, h, mid)) hi = mid; else lo = mid + 1; }
    cout << lo << endl;                                           // 4
    cout << canNguyen(99) << " " << canNguyen(100) << endl;       // 9 10
    return 0;
}
```
> Chú ý hai kiểu vòng lặp: tìm giá trị **nhỏ nhất** thoả (`hi = mid`, `lo = mid + 1`, `mid` lấy cận dưới); tìm giá trị **lớn nhất** thoả (`lo = mid`, `hi = mid − 1`, `mid` **lấy cận trên** `+1`) – sai chỗ này → lặp vô hạn.

## Dạng 2.4: Tìm kiếm tam phân (hàm lồi/lõm) và tìm đỉnh của dãy

```cpp
#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

double f(double x) { return (x - 2.5) * (x - 2.5) + 1; }      // hàm lồi, cực tiểu tại 2.5

int main() {
    double l = -100, r = 100;
    for (int it = 0; it < 100; it++) {                         // lặp cố định thay vì so sánh eps
        double m1 = l + (r - l) / 3, m2 = r - (r - l) / 3;
        if (f(m1) < f(m2)) r = m2; else l = m1;
    }
    cout << fixed << setprecision(3) << l << " " << f(l) << endl;     // 2.500 1.000

    // Dãy tăng rồi giảm (mountain): tìm chỉ số đỉnh bằng nhị phân
    vector<int> a = {1, 3, 8, 12, 9, 4, 2};
    int lo = 0, hi = a.size() - 1;
    while (lo < hi) {
        int m = lo + (hi - lo) / 2;
        if (a[m] < a[m + 1]) lo = m + 1; else hi = m;
    }
    cout << lo << " " << a[lo] << endl;                         // 3 12
    return 0;
}
```

## Dạng 2.5: Tìm kiếm trong mảng xoay vòng (Rotated Sorted Array)

Một trong hai nửa `[l, m]` hoặc `[m, r]` luôn **sắp xếp bình thường** → kiểm tra `x` có thuộc nửa đó không để chọn nửa cần đi tiếp.

```cpp
#include <iostream>
#include <vector>
using namespace std;

int timXoay(const vector<int> &a, int x) {
    int l = 0, r = a.size() - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] == x) return m;
        if (a[l] <= a[m]) {                                    // nửa trái sắp xếp
            if (a[l] <= x && x < a[m]) r = m - 1; else l = m + 1;
        } else {                                               // nửa phải sắp xếp
            if (a[m] < x && x <= a[r]) l = m + 1; else r = m - 1;
        }
    }
    return -1;
}
int minXoay(const vector<int> &a) {
    int l = 0, r = a.size() - 1;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] > a[r]) l = m + 1; else r = m;
    }
    return a[l];
}
int main() {
    vector<int> a = {4, 5, 6, 7, 0, 1, 2};
    cout << timXoay(a, 0) << " " << timXoay(a, 3) << " " << minXoay(a) << endl;   // 4 -1 0
    return 0;
}
```
> Nếu mảng có **phần tử trùng**, điều kiện `a[l] <= a[m]` không đủ (trường hợp `a[l] == a[m] == a[r]`) → phải thu hẹp `l++, r--`, xấu nhất `O(n)`.

## Dạng 2.6: Trung vị của hai mảng đã sắp xếp (K-th của hai mảng) – O(log(n+m))

Tìm phần tử thứ `k`: so sánh `a[k/2]` và `b[k/2]`; phần tử nhỏ hơn cùng `k/2 − 1` phần tử đứng trước nó chắc chắn **nhỏ hơn** phần tử thứ `k` → loại bỏ `k/2` phần tử.

```cpp
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

int kth(const vector<int> &a, int i, const vector<int> &b, int j, int k) {   // k tính từ 1
    int na = a.size(), nb = b.size();
    if (i >= na) return b[j + k - 1];
    if (j >= nb) return a[i + k - 1];
    if (k == 1) return min(a[i], b[j]);
    int h = k / 2;
    int ma = (i + h - 1 < na) ? a[i + h - 1] : INT_MAX;
    int mb = (j + h - 1 < nb) ? b[j + h - 1] : INT_MAX;
    if (ma < mb) return kth(a, i + h, b, j, k - h);
    return kth(a, i, b, j + h, k - h);
}
double trungVi(const vector<int> &a, const vector<int> &b) {
    int n = a.size() + b.size();
    if (n % 2) return kth(a, 0, b, 0, (n + 1) / 2);
    return (kth(a, 0, b, 0, n / 2) + kth(a, 0, b, 0, n / 2 + 1)) / 2.0;
}
int main() {
    cout << trungVi({1, 3}, {2}) << " " << trungVi({1, 2}, {3, 4}) << endl;    // 2 2.5
    return 0;
}
```

## Dạng 2.7: Tháp Hà Nội (chia bài toán n thành hai bài n−1)

Chuyển `n−1` đĩa sang cột phụ → chuyển đĩa lớn nhất → chuyển `n−1` đĩa từ cột phụ sang đích. `T(n) = 2T(n−1) + 1 = 2^n − 1`.

```cpp
#include <iostream>
using namespace std;

long long dem = 0;
void thap(int n, char a, char c, char b, bool in) {          // chuyển n đĩa từ a sang c, dùng b
    if (n == 0) return;
    thap(n - 1, a, b, c, in);
    dem++;
    if (in) cout << n << ":" << a << "->" << c << " ";
    thap(n - 1, b, c, a, in);
}
int main() {
    thap(2, 'A', 'C', 'B', true);                             // 1:A->B 2:A->C 1:B->C
    cout << endl;
    dem = 0; thap(10, 'A', 'C', 'B', false);
    cout << dem << endl;                                      // 1023
    return 0;
}
```

---

# 3. NHÓM B – CHIA ĐÔI, GIẢI CẢ HAI, TRỘN KẾT QUẢ

Mẫu: `solve(l, r) = gop(solve(l, m), solve(m+1, r), phần "băng qua giữa")`. Điểm mấu chốt: **xử lý các đáp án đi qua điểm giữa `m`** (cặp `i ≤ m < j`, đoạn chứa cả `m` và `m+1`, ...).

## Dạng 3.1: Sắp xếp trộn (Merge Sort)

`T(n) = 2T(n/2) + n` → `O(n log n)`, ổn định, cần `O(n)` bộ nhớ phụ.

```cpp
#include <iostream>
using namespace std;

int tmp[100];
void mergeSort(int a[], int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSort(a, l, m); mergeSort(a, m + 1, r);
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];     // <= để ổn định
    while (i <= m) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (k = l; k <= r; k++) a[k] = tmp[k];
}
int main() {
    int a[] = {38, 27, 43, 3, 9, 82, 10}, n = 7;
    mergeSort(a, 0, n - 1);
    for (int i = 0; i < n; i++) cout << a[i] << " ";            // 3 9 10 27 38 43 82
    cout << endl;
    return 0;
}
```

## Dạng 3.2: Đếm nghịch thế (Inversions) và cặp đảo ngược (Reverse Pairs)

- **Nghịch thế**: cặp `i < j` mà `a[i] > a[j]`. Khi trộn, mỗi lần lấy phần tử nửa **phải** trước, nó nghịch thế với **mọi phần tử còn lại của nửa trái** (`m − i + 1`).
- **Reverse pairs** (`a[i] > 2·a[j]`): đếm bằng hai con trỏ **trước** khi trộn (vì điều kiện khác điều kiện sắp xếp).

```cpp
#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;

vector<int> tmp;
ll nghichThe(vector<int> &a, int l, int r) {
    if (l >= r) return 0;
    int m = (l + r) / 2;
    ll res = nghichThe(a, l, m) + nghichThe(a, m + 1, r);
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else { res += m - i + 1; tmp[k++] = a[j++]; }
    }
    while (i <= m) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (k = l; k <= r; k++) a[k] = tmp[k];
    return res;
}
ll capDaoNguoc(vector<int> &a, int l, int r) {
    if (l >= r) return 0;
    int m = (l + r) / 2;
    ll res = capDaoNguoc(a, l, m) + capDaoNguoc(a, m + 1, r);
    int j = m + 1;
    for (int i = l; i <= m; i++) {                               // hai nửa đã sắp xếp
        while (j <= r && (ll)a[i] > 2LL * a[j]) j++;
        res += j - (m + 1);
    }
    int i = l, jj = m + 1, k = l;
    while (i <= m && jj <= r) tmp[k++] = (a[i] <= a[jj]) ? a[i++] : a[jj++];
    while (i <= m) tmp[k++] = a[i++];
    while (jj <= r) tmp[k++] = a[jj++];
    for (k = l; k <= r; k++) a[k] = tmp[k];
    return res;
}
int main() {
    vector<int> a = {2, 4, 1, 3, 5};
    tmp.assign(a.size(), 0);
    cout << nghichThe(a, 0, a.size() - 1) << endl;                // 3
    vector<int> b = {1, 3, 2, 3, 1};
    tmp.assign(b.size(), 0);
    cout << capDaoNguoc(b, 0, b.size() - 1) << endl;              // 2
    return 0;
}
```
> Cùng khung này: đếm số phần tử nhỏ hơn bên phải, đếm đoạn có tổng trong `[L, R]` (trên tổng tiền tố).

## Dạng 3.3: Quick Sort, Quick Select (phần tử thứ k), phân hoạch 3 đường

- `Quick Sort`: trung bình `O(n log n)`, xấu nhất `O(n²)` → chọn **pivot ngẫu nhiên**.
- `Quick Select`: chỉ đệ quy vào **một** phía chứa vị trí `k` → trung bình `O(n)`.
- **3-way partition** (`< pivot`, `= pivot`, `> pivot`) xử lý tốt nhiều phần tử trùng.

```cpp
#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>
using namespace std;

void quickSort3(vector<int> &a, int l, int r) {
    if (l >= r) return;
    int p = a[l + rand() % (r - l + 1)];
    int lt = l, i = l, gt = r;                                   // [l,lt) < p ; [lt,i) = p ; (gt,r] > p
    while (i <= gt) {
        if (a[i] < p) swap(a[i++], a[lt++]);
        else if (a[i] > p) swap(a[i], a[gt--]);
        else i++;
    }
    quickSort3(a, l, lt - 1);
    quickSort3(a, gt + 1, r);
}
int quickSelect(vector<int> a, int k) {                          // phần tử nhỏ thứ k (k từ 0)
    int l = 0, r = a.size() - 1;
    while (true) {
        if (l == r) return a[l];
        int p = a[l + rand() % (r - l + 1)];
        int lt = l, i = l, gt = r;
        while (i <= gt) {
            if (a[i] < p) swap(a[i++], a[lt++]);
            else if (a[i] > p) swap(a[i], a[gt--]);
            else i++;
        }
        if (k < lt) r = lt - 1;
        else if (k > gt) l = gt + 1;
        else return p;
    }
}
int main() {
    vector<int> a = {4, 1, 4, 2, 4, 3};
    quickSort3(a, 0, a.size() - 1);
    for (int x : a) cout << x << " ";                            // 1 2 3 4 4 4
    cout << endl;
    vector<int> b = {3, 2, 1, 5, 6, 4};
    cout << quickSelect(b, b.size() - 2) << endl;                // 5 (phần tử lớn thứ 2)
    return 0;
}
```

## Dạng 3.4: Dãy con liên tiếp có tổng lớn nhất (Max Subarray)

Đáp án thuộc một trong ba trường hợp: **nằm hẳn bên trái**, **nằm hẳn bên phải**, hoặc **băng qua giữa** (= đoạn dài nhất kết thúc tại `m` + đoạn dài nhất bắt đầu tại `m+1`). `O(n log n)` (có lời giải Kadane `O(n)`, nhưng khung này dùng cho segment tree).

```cpp
#include <iostream>
#include <algorithm>
#include <climits>
using namespace std;

int maxSub(int a[], int l, int r) {
    if (l == r) return a[l];
    int m = (l + r) / 2;
    int best = max(maxSub(a, l, m), maxSub(a, m + 1, r));
    int s = 0, trai = INT_MIN, phai = INT_MIN;
    for (int i = m; i >= l; i--) { s += a[i]; trai = max(trai, s); }
    s = 0;
    for (int i = m + 1; i <= r; i++) { s += a[i]; phai = max(phai, s); }
    return max(best, trai + phai);
}
int main() {
    int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4};
    cout << maxSub(a, 0, 8) << endl;                              // 6 (4 -1 2 1)
    return 0;
}
```

## Dạng 3.5: Phần tử chiếm đa số (Majority Element)

Phần tử đa số của cả mảng phải là đa số của **ít nhất một nửa**. Tìm đa số mỗi nửa; nếu khác nhau thì đếm lại trong đoạn.

```cpp
#include <iostream>
using namespace std;

int dem(int a[], int l, int r, int x) { int c = 0; for (int i = l; i <= r; i++) c += a[i] == x; return c; }
int daSo(int a[], int l, int r) {
    if (l == r) return a[l];
    int m = (l + r) / 2;
    int x = daSo(a, l, m), y = daSo(a, m + 1, r);
    if (x == y) return x;
    return dem(a, l, r, x) > dem(a, l, r, y) ? x : y;           // ứng viên thắng chưa chắc > n/2
}
int main() {
    int a[] = {2, 2, 1, 1, 1, 2, 2}, n = 7;
    int x = daSo(a, 0, n - 1);
    cout << x << " " << (dem(a, 0, n - 1, x) > n / 2 ? "co" : "khong") << endl;    // 2 co
    return 0;
}
```
> Đề đảm bảo có đa số thì thôi kiểm tra; nếu không đảm bảo phải **đếm lại** ở cuối. (Có lời giải Boyer–Moore `O(n)`.)

## Dạng 3.6: Cặp điểm gần nhau nhất (Closest Pair of Points)

Sắp xếp theo `x`, chia đôi bằng đường thẳng đứng. `d = min(d_trái, d_phải)`. Chỉ cần xét các điểm trong dải **|x − x_giữa| < d**, sắp theo `y`; mỗi điểm chỉ so với **tối đa ~7** điểm kế tiếp (có `y` chênh `< d`). Bản dưới dùng `sort` dải theo `y` → `O(n log² n)`; trộn theo `y` trong đệ quy → `O(n log n)`.

```cpp
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>
using namespace std;

struct P { double x, y; };
double kc(const P &a, const P &b) { return hypot(a.x - b.x, a.y - b.y); }

double gan(vector<P> &p, int l, int r) {                         // p đã sắp theo x
    if (r - l + 1 <= 3) {
        double d = 1e18;
        for (int i = l; i <= r; i++) for (int j = i + 1; j <= r; j++) d = min(d, kc(p[i], p[j]));
        return d;
    }
    int m = (l + r) / 2;
    double midx = p[m].x;
    double d = min(gan(p, l, m), gan(p, m + 1, r));
    vector<P> dai;
    for (int i = l; i <= r; i++) if (fabs(p[i].x - midx) < d) dai.push_back(p[i]);
    sort(dai.begin(), dai.end(), [](const P &a, const P &b) { return a.y < b.y; });
    for (size_t i = 0; i < dai.size(); i++)
        for (size_t j = i + 1; j < dai.size() && dai[j].y - dai[i].y < d; j++)
            d = min(d, kc(dai[i], dai[j]));
    return d;
}
int main() {
    vector<P> p = {{2, 3}, {12, 30}, {40, 50}, {5, 1}, {12, 10}, {3, 4}};
    sort(p.begin(), p.end(), [](const P &a, const P &b) { return a.x < b.x; });
    cout << fixed << setprecision(4) << gan(p, 0, p.size() - 1) << endl;    // 1.4142
    return 0;
}
```

## Dạng 3.7: Nhân số lớn Karatsuba

`x·y` với `x = a·10^m + b`, `y = c·10^m + d`:
`x·y = ac·10^(2m) + ((a+b)(c+d) − ac − bd)·10^m + bd` → **3** phép nhân con thay vì 4 → `O(n^1.585)`.

```cpp
#include <iostream>
using namespace std;
typedef long long ll;

int soChuSo(ll x) { int c = 0; while (x) { c++; x /= 10; } return c; }
ll karatsuba(ll x, ll y) {
    if (x < 10 || y < 10) return x * y;
    int n = max(soChuSo(x), soChuSo(y)), m = n / 2;
    ll p = 1; for (int i = 0; i < m; i++) p *= 10;
    ll a = x / p, b = x % p, c = y / p, d = y % p;
    ll ac = karatsuba(a, c), bd = karatsuba(b, d);
    ll giua = karatsuba(a + b, c + d) - ac - bd;
    return ac * p * p + giua * p + bd;
}
int main() {
    cout << karatsuba(1234, 5678) << endl;                       // 7006652
    ll x = 12345678, y = 87654321;
    cout << karatsuba(x, y) << " " << (karatsuba(x, y) == x * y ? "dung" : "sai") << endl;
    return 0;
}
```
> Cùng ý tưởng: **Strassen** (nhân ma trận `7T(n/2) + n²` → `O(n^2.807)`), **FFT/NTT** nhân đa thức `O(n log n)`.

## Dạng 3.8: Lát gạch chữ L (Tromino Tiling)

Bàn cờ `2^k × 2^k` thiếu một ô: đặt **một** quân chữ L vào **tâm** sao cho phủ 1 ô của mỗi góc phần tư **không** chứa ô thiếu → mỗi góc phần tư lại thành bài toán cùng dạng.

```cpp
#include <iostream>
#include <iomanip>
using namespace std;

int g[8][8], dem = 0;
void lat(int tx, int ty, int bx, int by, int sz) {              // (tx,ty) góc trên-trái; (bx,by) ô thiếu
    if (sz == 1) return;
    int id = ++dem, h = sz / 2;
    int cx = tx + h, cy = ty + h;
    // tâm của bốn góc phần tư: (cx-1,cy-1) (cx-1,cy) (cx,cy-1) (cx,cy)
    int qx[4] = {tx, tx, tx + h, tx + h}, qy[4] = {ty, ty + h, ty, ty + h};
    int ox[4] = {cx - 1, cx - 1, cx, cx}, oy[4] = {cy - 1, cy, cy - 1, cy};
    for (int q = 0; q < 4; q++) {
        int nbx, nby;
        if (bx >= qx[q] && bx < qx[q] + h && by >= qy[q] && by < qy[q] + h) { nbx = bx; nby = by; }
        else { g[ox[q]][oy[q]] = id; nbx = ox[q]; nby = oy[q]; }   // ô nằm ở tâm được phủ bởi quân L này
        lat(qx[q], qy[q], nbx, nby, h);
    }
}
int main() {
    int n = 4;
    g[0][0] = 0;                                                  // ô thiếu (0,0) để giá trị 0
    lat(0, 0, 0, 0, n);
    for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) cout << setw(2) << g[i][j] << " "; cout << endl; }
    cout << dem << endl;                                          // 5 quân (=(16-1)/3); mỗi số là mã một quân chữ L, ô 0 là ô thiếu
    return 0;
}
```

## Dạng 3.9: Đường chân trời (Skyline Problem) – trộn hai đường chân trời

Mỗi toà nhà `(l, r, h)` → đường `{(l,h), (r,0)}`. Trộn hai đường như trộn hai dãy: duy trì chiều cao hiện tại của mỗi bên, chiều cao đầu ra = `max`; chỉ ghi điểm khi chiều cao **thay đổi**.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef pair<int,int> pii;

vector<pii> tron(const vector<pii> &a, const vector<pii> &b) {
    vector<pii> r;
    size_t i = 0, j = 0; int h1 = 0, h2 = 0;
    auto them = [&](int x, int h) { if (r.empty() || r.back().second != h) r.push_back({x, h}); };
    while (i < a.size() && j < b.size()) {
        int x;
        if (a[i].first < b[j].first) { x = a[i].first; h1 = a[i++].second; }
        else if (a[i].first > b[j].first) { x = b[j].first; h2 = b[j++].second; }
        else { x = a[i].first; h1 = a[i++].second; h2 = b[j++].second; }
        them(x, max(h1, h2));
    }
    while (i < a.size()) { them(a[i].first, a[i].second); i++; }
    while (j < b.size()) { them(b[j].first, b[j].second); j++; }
    return r;
}
vector<pii> skyline(const vector<vector<int>> &b, int l, int r) {
    if (l == r) return {{b[l][0], b[l][2]}, {b[l][1], 0}};
    int m = (l + r) / 2;
    return tron(skyline(b, l, m), skyline(b, m + 1, r));
}
int main() {
    vector<vector<int>> b = {{2, 9, 10}, {3, 7, 15}, {5, 12, 12}, {15, 20, 10}, {19, 24, 8}};
    for (auto &p : skyline(b, 0, b.size() - 1)) cout << "(" << p.first << "," << p.second << ") ";
    cout << endl;                       // (2,10) (3,15) (7,12) (12,0) (15,10) (20,8) (24,0)
    return 0;
}
```

## Dạng 3.10: Sinh mã Gray bằng phản chiếu

`Gray(n)` = `Gray(n−1)` (thêm bit 0) rồi **đảo ngược** `Gray(n−1)` (thêm bit 1). Cùng tư tưởng đệ quy "phản chiếu" dùng để sinh các dãy tổ hợp đặc biệt.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> gray(int n) {
    if (n == 0) return {0};
    vector<int> t = gray(n - 1), r = t;
    for (int i = (int)t.size() - 1; i >= 0; i--) r.push_back(t[i] | (1 << (n - 1)));
    return r;
}
int main() {
    for (int x : gray(3)) cout << x << " ";                       // 0 1 3 2 6 7 5 4
    cout << endl;
    return 0;
}
```

## Dạng 3.11: Tiền tố chung dài nhất bằng chia đôi

```cpp
#include <iostream>
#include <string>
#include <vector>
using namespace std;

string chung(const string &a, const string &b) {
    size_t i = 0;
    while (i < a.size() && i < b.size() && a[i] == b[i]) i++;
    return a.substr(0, i);
}
string lcp(const vector<string> &v, int l, int r) {
    if (l == r) return v[l];
    int m = (l + r) / 2;
    return chung(lcp(v, l, m), lcp(v, m + 1, r));
}
int main() {
    vector<string> v = {"flower", "flow", "flight"};
    cout << lcp(v, 0, v.size() - 1) << endl;                      // fl
    return 0;
}
```

---

# 4. NHÓM C – CHIA ĐỂ TRỊ TRÊN CẤU TRÚC ĐẶC BIỆT

## Dạng 4.1: Dựng cây nhị phân cân bằng từ mảng đã sắp xếp

Phần tử giữa làm gốc; nửa trái → cây con trái; nửa phải → cây con phải. Chiều cao `O(log n)`. (Tương tự: dựng cây từ duyệt tiền tự + trung tự, dựng segment tree.)

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Node { int v; Node *l, *r; };
Node *dung(const vector<int> &a, int l, int r) {
    if (l > r) return NULL;
    int m = (l + r) / 2;
    return new Node{a[m], dung(a, l, m - 1), dung(a, m + 1, r)};
}
void tienTu(Node *x) { if (!x) return; cout << x->v << " "; tienTu(x->l); tienTu(x->r); }
int main() {
    vector<int> a = {-10, -3, 0, 5, 9};
    tienTu(dung(a, 0, a.size() - 1));                             // 0 -10 -3 5 9
    cout << endl;
    return 0;
}
```

## Dạng 4.2: Cây phân đoạn (Segment Tree) – chia đôi đoạn để truy vấn

Nút quản lý đoạn `[l, r]`; truy vấn `[u, v]`: đoạn nút nằm **trọn** trong truy vấn → trả luôn; **không giao** → trả phần tử trung hoà; còn lại → hỏi hai con. `O(log n)` mỗi truy vấn/cập nhật.

```cpp
#include <iostream>
using namespace std;

int a[] = {1, 3, 5, 7, 9, 11}, t[4 * 6];
void dung(int x, int l, int r) {
    if (l == r) { t[x] = a[l]; return; }
    int m = (l + r) / 2;
    dung(2 * x, l, m); dung(2 * x + 1, m + 1, r);
    t[x] = t[2 * x] + t[2 * x + 1];
}
int hoi(int x, int l, int r, int u, int v) {
    if (v < l || r < u) return 0;
    if (u <= l && r <= v) return t[x];
    int m = (l + r) / 2;
    return hoi(2 * x, l, m, u, v) + hoi(2 * x + 1, m + 1, r, u, v);
}
void capNhat(int x, int l, int r, int i, int val) {
    if (l == r) { t[x] = val; return; }
    int m = (l + r) / 2;
    if (i <= m) capNhat(2 * x, l, m, i, val); else capNhat(2 * x + 1, m + 1, r, i, val);
    t[x] = t[2 * x] + t[2 * x + 1];
}
int main() {
    dung(1, 0, 5);
    cout << hoi(1, 0, 5, 1, 3) << " ";                            // 15
    capNhat(1, 0, 5, 2, 10);
    cout << hoi(1, 0, 5, 1, 3) << " " << hoi(1, 0, 5, 0, 5) << endl;   // 20 41
    return 0;
}
```

## Dạng 4.3: Thêm ngoặc vào biểu thức (Different Ways to Add Parentheses)

Với mỗi **toán tử** làm phép tính **cuối cùng**: kết quả = mọi tổ hợp `(kq vế trái) op (kq vế phải)`. Số kết quả tăng theo số Catalan; có thể thêm ghi nhớ (memo) theo xâu con.

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

vector<int> tinh(const string &s) {
    vector<int> res;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (c == '+' || c == '-' || c == '*') {
            vector<int> L = tinh(s.substr(0, i)), R = tinh(s.substr(i + 1));
            for (int a : L) for (int b : R) res.push_back(c == '+' ? a + b : c == '-' ? a - b : a * b);
        }
    }
    if (res.empty()) res.push_back(stoi(s));                      // chỉ là một số
    return res;
}
int main() {
    for (string s : {"2-1-1", "2*3-4*5"}) {
        vector<int> r = tinh(s); sort(r.begin(), r.end());
        for (int x : r) cout << x << " ";
        cout << endl;                                              // 0 2  /  -34 -14 -10 -10 10
    }
    return 0;
}
```

## Dạng 4.4: Chia đôi trong không gian giá trị / đáp án

Khi đề cho khoảng `[lo, hi]` và hỏi "đếm số cặp ≤ X", "K-th nhỏ nhất trong bảng nhân", ... → tìm nhị phân trên giá trị `X` rồi **đếm** bằng hai con trỏ/công thức. (Cùng khung dạng 2.3.)

```cpp
#include <iostream>
using namespace std;
typedef long long ll;

// Phần tử nhỏ thứ k trong bảng nhân n x m (a[i][j] = i*j)
ll demNhoHon(ll n, ll m, ll x) {                                  // số ô có giá trị <= x
    ll c = 0;
    for (ll i = 1; i <= n; i++) c += min(m, x / i);
    return c;
}
int main() {
    ll n = 3, m = 3, k = 5;
    ll lo = 1, hi = n * m;
    while (lo < hi) {
        ll mid = (lo + hi) / 2;
        if (demNhoHon(n, m, mid) >= k) hi = mid; else lo = mid + 1;
    }
    cout << lo << endl;                                           // 3 (bảng sắp xếp: 1 2 2 3 3 4 6 6 9 → phần tử thứ 5 là 3)
    return 0;
}
```

---

# 5. NHÓM D – TỐI ƯU QUY HOẠCH ĐỘNG BẰNG CHIA ĐỂ TRỊ

**Nhận dạng**: `dp[j][i] = min_{k<i} dp[j−1][k] + cost(k+1, i)` và vị trí chọn tối ưu `opt(i)` **không giảm** theo `i` (điều kiện thường kiểm chứng bằng bất đẳng thức tứ giác `cost(a,c)+cost(b,d) ≤ cost(a,d)+cost(b,c)`). Tính hàng `i = mid` bằng cách duyệt `k ∈ [optl, optr]`, rồi đệ quy: nửa trái dùng `[optl, opt]`, nửa phải dùng `[opt, optr]`. Mỗi tầng đệ quy duyệt tổng `O(n)` → `O(m · n log n)` thay vì `O(m · n²)`.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

const ll INF = (ll)4e18;
const int N = 100;
ll pre[N], dp[2][N];
ll cost(int l, int r) { ll s = pre[r] - pre[l - 1]; return s * s; }      // chi phí chia nhóm = (tổng)^2

void tinh(int cur, int l, int r, int optl, int optr) {
    if (l > r) return;
    int mid = (l + r) / 2, best = -1;
    ll bv = INF;
    for (int k = optl; k <= min(mid - 1, optr); k++) {
        if (dp[cur ^ 1][k] == INF) continue;
        ll v = dp[cur ^ 1][k] + cost(k + 1, mid);
        if (v < bv) { bv = v; best = k; }
    }
    dp[cur][mid] = bv;
    tinh(cur, l, mid - 1, optl, best == -1 ? optr : best);
    tinh(cur, mid + 1, r, best == -1 ? optl : best, optr);
}
int main() {
    int a[] = {1, 2, 3, 4, 5}, n = 5;
    for (int i = 1; i <= n; i++) pre[i] = pre[i - 1] + a[i - 1];
    for (int m = 2; m <= 3; m++) {
        for (int c = 0; c < 2; c++) for (int i = 0; i <= n; i++) dp[c][i] = INF;
        dp[0][0] = 0;
        for (int j = 1; j <= m; j++) {
            int cur = j & 1;
            dp[cur][0] = INF;
            tinh(cur, 1, n, 0, n - 1);
        }
        // đối chiếu bằng quy hoạch động O(m n^2)
        vector<vector<ll>> f(m + 1, vector<ll>(n + 1, INF));
        f[0][0] = 0;
        for (int j = 1; j <= m; j++)
            for (int i = 1; i <= n; i++)
                for (int k = 0; k < i; k++) if (f[j - 1][k] != INF) f[j][i] = min(f[j][i], f[j - 1][k] + cost(k + 1, i));
        cout << m << " nhom: " << dp[m & 1][n] << " " << f[m][n] << endl;
    }
    return 0;
}
```
> Cùng họ: **Knuth optimization** (`opt[i][j-1] ≤ opt[i][j] ≤ opt[i+1][j]`, `O(n²)`), **Convex Hull Trick**, **Li Chao**, và **CDQ divide and conquer** (chia đôi theo thời gian, xử lý ảnh hưởng của nửa trái lên nửa phải).

---

# 6. BẢNG NHẬN DẠNG ĐỀ BÀI

| Dấu hiệu trong đề | Kỹ thuật | Mục |
|---|---|---|
| Mảng đã sắp xếp, tìm vị trí / đếm / đầu tiên ≥ x | Tìm nhị phân, lower/upper bound | 2.1 |
| `a^n`, `n` rất lớn, Fibonacci thứ `10^18`, truy hồi tuyến tính | Luỹ thừa nhanh / nhân ma trận | 2.2 |
| "Cực tiểu hoá giá trị lớn nhất", "cực đại hoá giá trị nhỏ nhất", kiểm tra khả thi đơn điệu | **Tìm nhị phân trên đáp án** | 2.3, 4.4 |
| Hàm lồi/lõm một biến, dãy tăng rồi giảm | Tìm tam phân / nhị phân trên đỉnh | 2.4 |
| Mảng sắp xếp bị xoay | Nhị phân + xác định nửa sắp xếp | 2.5 |
| Trung vị / phần tử thứ k của hai mảng đã sắp | Loại `k/2` phần tử mỗi bước | 2.6 |
| Nhiều bước cùng dạng, giảm `n → n−1` hai nhánh (Hà Nội) | Đệ quy | 2.7 |
| Sắp xếp ổn định, đếm cặp (i<j) thoả điều kiện giữa hai phần tử | Merge sort + đếm khi trộn | 3.1, 3.2 |
| Phần tử thứ k, trung vị không cần sắp hết | Quick select | 3.3 |
| Đoạn con có tổng lớn nhất, "đoạn băng qua giữa" | Chia đôi + xử lý qua giữa | 3.4 |
| Hai điểm gần nhất, bài hình học hai nửa mặt phẳng | Closest pair | 3.6 |
| Nhân số/đa thức/ma trận lớn | Karatsuba, Strassen, FFT | 3.7 |
| Bàn cờ `2^k` thiếu ô, phủ bằng khối đồng dạng | Chia 4 góc phần tư | 3.8 |
| Trộn hai kết cấu đã tính xong (đường chân trời, nhị phân...) | Merge hai kết quả con | 3.9 |
| Tính theo **mọi cách đặt ngoặc / mọi cách chia** | Thử mọi vị trí cắt, tích Descartes các kết quả | 4.3 |
| Truy vấn đoạn + cập nhật điểm | Segment tree | 4.2 |
| `dp[j][i] = min dp[j-1][k] + cost(k+1,i)` với `opt` đơn điệu | D&C optimization | 5 |

**Quy tắc chọn nhanh**: *bỏ nửa → nhị phân*. *Nửa trái + nửa phải + thứ đi qua giữa → chia đôi và trộn*. *Câu hỏi "nhỏ nhất của lớn nhất" → nhị phân đáp án*. *Bài con chồng lấn → đừng dùng chia để trị, dùng quy hoạch động*.

---

# 7. LỖI SINH VIÊN HAY MẮC

1. **Thiếu hoặc sai trường hợp cơ sở** → đệ quy vô hạn (đặc biệt khi `l == r`, `n == 0`, `n == 1`).
2. **Chia không thu nhỏ**: `solve(l, m)` với `m = (l + r) / 2` khi `r = l + 1` ổn, nhưng viết `solve(l, m)` và `solve(m, r)` thì lặp vô hạn (phải `m + 1` hoặc `m − 1` nhất quán).
3. **Tràn số khi tính giữa**: `(l + r) / 2` với `l, r` lớn → `l + (r − l) / 2`.
4. **Luỹ thừa nhanh gọi hai lần** `f(n/2) * f(n/2)` → quay về `O(n)` (hoặc `O(2^n)`); phải lưu vào biến.
5. **Nhị phân trên đáp án**: nhầm vòng lặp "nhỏ nhất thoả" với "lớn nhất thoả" (`mid` cận dưới/cận trên) → lặp vô hạn; khoảng `[lo, hi]` không chứa đáp án; hàm kiểm tra **không đơn điệu**.
6. **Merge sort**: dùng `<` thay `<=` làm mất tính ổn định; quên chép mảng phụ về; khai báo mảng phụ cục bộ trong đệ quy → `O(n log n)` bộ nhớ và chậm.
7. **Đếm nghịch thế**: cộng `m − i` thay vì `m − i + 1`; đếm cặp "đảo ngược" khi mảng **đã bị trộn** (phải đếm trước khi trộn).
8. **Quick sort** với pivot cố định `a[l]` trên mảng đã sắp xếp → `O(n²)`; không xử lý phần tử trùng → dùng phân hoạch 3 đường.
9. **Closest pair**: bỏ sót các cặp đi qua đường chia; so sánh dải với `d` cũ nhưng không cập nhật `d` trong vòng lặp; dải không được sắp theo `y`.
10. **Mảng xoay**: quên rằng khi `a[l] == a[m] == a[r]` (có trùng) không phân biệt được nửa nào sắp xếp.
11. **Trung vị hai mảng**: quên trường hợp một mảng rỗng/ hết phần tử, `k/2` vượt quá độ dài mảng; chia số nguyên khi tính trung bình (`/2` thay vì `/2.0`).
12. **Dùng chia để trị khi bài con chồng lấn** (Fibonacci, tổ hợp `C(n,k)` đệ quy) → bùng nổ mũ; dùng ghi nhớ hoặc quy hoạch động.
13. **Truyền mảng/xâu theo giá trị** (copy `O(n)` mỗi lần gọi) hoặc `substr` trong đệ quy → thêm một hệ số `n` vào độ phức tạp; truyền chỉ số `l, r` và tham chiếu.
14. **Tràn ngăn xếp** với độ sâu `10^5–10^6` (chia không đều: `T(n) = T(n−1) + …`) → kiểm tra chia có cân bằng không.
15. **D&C optimization**: áp dụng khi `opt` **không** đơn điệu (sai kết quả mà vẫn chạy nhanh) – cần chứng minh/kiểm chứng bằng brute force; quên điều kiện biên khi `dp` trước là `INF`.

---

## Tài liệu tham khảo

- Nguyễn Duy Phương, Nguyễn Mạnh Sơn. *Bài giảng Cấu trúc dữ liệu và giải thuật*, Chương Thiết kế thuật toán (Chia để trị). Học viện Công nghệ Bưu chính Viễn thông, 2020.
- Cormen, Leiserson, Rivest, Stein. *Introduction to Algorithms*, Chapter 4 (Divide-and-Conquer).
- Dasgupta, Papadimitriou, Vazirani. *Algorithms*, Chapter 2.
