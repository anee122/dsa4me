# TỔNG HỢP CÁC DẠNG BÀI CẤU TRÚC DỮ LIỆU VÀ GIẢI THUẬT (C++)

> Bám theo cấu trúc bài giảng *Cấu trúc dữ liệu và giải thuật* (PTIT, 2020) – 6 chương.
> Mỗi dạng gồm: **nhận dạng bài → ý tưởng → độ phức tạp → code mẫu C++ hoàn chỉnh**.
> Code viết theo phong cách C-style quen thuộc với sinh viên (mảng toàn cục, hàm `khoitao`, `sinh`, `in`...), mỗi đoạn là một chương trình độc lập, đã biên dịch thử với `g++ -std=c++17`.

## Mục lục

1. [Độ phức tạp thuật toán](#chương-1-độ-phức-tạp-thuật-toán)
2. [Các lược đồ thuật toán kinh điển](#chương-2-các-lược-đồ-thuật-toán-kinh-điển)
   - 2.1 Thuật toán sinh · 2.2 Đệ quy · 2.3 Quay lui · 2.4 Tham lam · 2.5 Chia để trị · 2.6 Nhánh cận · 2.7 Quy hoạch động
3. [Sắp xếp và tìm kiếm](#chương-3-sắp-xếp-và-tìm-kiếm)
4. [Danh sách liên kết, ngăn xếp, hàng đợi](#chương-4-danh-sách-liên-kết-ngăn-xếp-hàng-đợi)
5. [Cây nhị phân, BST, AVL](#chương-5-cây-nhị-phân)
6. [Đồ thị](#chương-6-đồ-thị)
7. [Bảng nhận dạng đề bài → thuật toán](#chương-7-bảng-nhận-dạng-đề-bài)
8. [Lỗi sinh viên hay mắc](#chương-8-lỗi-sinh-viên-hay-mắc)

---

# CHƯƠNG 1. ĐỘ PHỨC TẠP THUẬT TOÁN

## 1.1 Các lớp độ phức tạp thường gặp

| Ký hiệu | Tên | Ví dụ điển hình | n tối đa (≈1 giây) |
|---|---|---|---|
| O(1) | Hằng | truy cập `a[i]`, push/pop stack | — |
| O(log n) | Logarit | tìm kiếm nhị phân, lũy thừa nhanh | 10^18 |
| O(n) | Tuyến tính | duyệt mảng, tìm kiếm tuyến tính | 10^7–10^8 |
| O(n log n) | | merge/quick/heap sort | 10^6 |
| O(n²) | Bình phương | bubble/selection/insertion, QHĐ 2 chiều | 5·10^3 |
| O(n³) | Lập phương | Floyd–Warshall | 400 |
| O(2ⁿ) | Mũ | duyệt tập con, quay lui không cắt tỉa | 20–25 |
| O(n!) | Giai thừa | duyệt hoán vị | 10–11 |

## 1.2 Quy tắc tính nhanh

- **Quy tắc cộng**: hai đoạn nối tiếp → lấy max. `O(f) + O(g) = O(max(f,g))`.
- **Quy tắc nhân**: vòng lặp lồng nhau → nhân.
- **Vòng lặp nhân đôi** (`i *= 2`) → O(log n).
- **Đệ quy**: giải công thức truy hồi, ví dụ `T(n) = 2T(n/2) + n` → O(n log n) (Master theorem).

## 1.3 Code mẫu: ba vòng lặp điển hình

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 16;
    long long dem = 0;

    // O(n): một vòng
    for (int i = 1; i <= n; i++) dem++;

    // O(n^2): hai vòng lồng
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) dem++;

    // O(log n): biến nhân đôi
    for (int i = 1; i <= n; i *= 2) dem++;

    // O(n log n): vòng ngoài n, vòng trong log n
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j *= 2) dem++;

    // O(sqrt n): kiểm tra nguyên tố
    for (int i = 2; (long long)i * i <= n; i++) dem++;

    cout << dem << endl;
    return 0;
}
```

---

# CHƯƠNG 2. CÁC LƯỢC ĐỒ THUẬT TOÁN KINH ĐIỂN

## 2.1 THUẬT TOÁN SINH (Generative Algorithm)

**Nhận dạng**: bài yêu cầu liệt kê *tất cả* cấu hình tổ hợp (xâu nhị phân, tập con, tổ hợp, hoán vị) **theo thứ tự từ điển**, và có thể xác định được *cấu hình đầu* và *cấu hình kế tiếp*.

**Khung chung**:
```
khoitao();               // cấu hình đầu tiên
while (chua_cuoi) {
    in();
    sinh();              // từ cấu hình hiện tại → cấu hình kế tiếp, hoặc đặt chua_cuoi = false
}
```
**Độ phức tạp**: O(số cấu hình × chi phí sinh một cấu hình).

### Dạng 1: Xâu nhị phân độ dài n

Quy tắc: tìm bit 0 phải nhất, đổi thành 1, các bit sau đó đặt về 0 (giống cộng 1 vào số nhị phân).

```cpp
#include <iostream>
using namespace std;

int n, a[100];
bool chuacuoi;

void khoitao() {
    for (int i = 1; i <= n; i++) a[i] = 0;
    chuacuoi = true;
}
void in() {
    for (int i = 1; i <= n; i++) cout << a[i];
    cout << endl;
}
void sinh() {
    int i = n;
    while (i >= 1 && a[i] == 1) { a[i] = 0; i--; }
    if (i == 0) chuacuoi = false;
    else a[i] = 1;
}
int main() {
    n = 3;
    khoitao();
    while (chuacuoi) { in(); sinh(); }
    return 0;
}
```

### Dạng 2: Tổ hợp chập k của n phần tử

Quy tắc: tìm vị trí `i` lớn nhất mà `a[i] < n - k + i`; tăng `a[i]` lên 1; các phần tử sau `a[j] = a[j-1] + 1`.

```cpp
#include <iostream>
using namespace std;

int n, k, a[100];
bool chuacuoi;

void khoitao() {
    for (int i = 1; i <= k; i++) a[i] = i;
    chuacuoi = true;
}
void in() {
    for (int i = 1; i <= k; i++) cout << a[i] << " ";
    cout << endl;
}
void sinh() {
    int i = k;
    while (i >= 1 && a[i] == n - k + i) i--;
    if (i == 0) { chuacuoi = false; return; }
    a[i]++;
    for (int j = i + 1; j <= k; j++) a[j] = a[j - 1] + 1;
}
int main() {
    n = 5; k = 3;
    khoitao();
    while (chuacuoi) { in(); sinh(); }
    return 0;
}
```

### Dạng 3: Hoán vị của n phần tử (hoán vị kế tiếp)

Quy tắc: tìm `i` lớn nhất sao cho `a[i] < a[i+1]`; tìm `j` lớn nhất sao cho `a[j] > a[i]`; đổi chỗ `a[i], a[j]`; đảo ngược đoạn `a[i+1..n]`.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int n, a[100];
bool chuacuoi;

void khoitao() {
    for (int i = 1; i <= n; i++) a[i] = i;
    chuacuoi = true;
}
void in() {
    for (int i = 1; i <= n; i++) cout << a[i] << " ";
    cout << endl;
}
void sinh() {
    int i = n - 1;
    while (i >= 1 && a[i] > a[i + 1]) i--;
    if (i == 0) { chuacuoi = false; return; }
    int j = n;
    while (a[j] < a[i]) j--;
    swap(a[i], a[j]);
    reverse(a + i + 1, a + n + 1);
}
int main() {
    n = 3;
    khoitao();
    while (chuacuoi) { in(); sinh(); }
    return 0;
}
```

> Cách ngắn gọn khi thi: `do { ... } while (next_permutation(a + 1, a + n + 1));`

### Dạng 4: Phân hoạch số tự nhiên n thành tổng các số nguyên dương

Mỗi cấu hình là dãy không tăng `a[1] ≥ a[2] ≥ ... ≥ a[k]` có tổng n. Sinh kế tiếp: bỏ các số 1 ở cuối (gom vào `d`), giảm số cuối > 1 đi 1, phần còn lại `d+1` chia thành các phần bằng giá trị đó.

```cpp
#include <iostream>
using namespace std;

int n, k, a[100];
bool chuacuoi;

void khoitao() { k = 1; a[1] = n; chuacuoi = true; }
void in() {
    for (int i = 1; i <= k; i++) cout << a[i] << (i < k ? "+" : "");
    cout << endl;
}
void sinh() {
    int i = k;
    while (i >= 1 && a[i] == 1) i--;
    if (i == 0) { chuacuoi = false; return; }
    int d = k - i;          // số các số 1 bị bỏ
    k = i;
    a[i]--;
    int r = d + 1, q = r / a[i], s = r % a[i];
    for (int j = 1; j <= q; j++) a[++k] = a[i];
    if (s > 0) a[++k] = s;
}
int main() {
    n = 5;
    khoitao();
    while (chuacuoi) { in(); sinh(); }
    return 0;
}
```

### Dạng 5: Mã Gray (hai cấu hình liền kề khác nhau đúng 1 bit)

Công thức: `gray(i) = i ^ (i >> 1)`.

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 3;
    for (int i = 0; i < (1 << n); i++) {
        int g = i ^ (i >> 1);
        for (int b = n - 1; b >= 0; b--) cout << ((g >> b) & 1);
        cout << endl;
    }
    return 0;
}
```

### Dạng 6: Duyệt mọi tập con bằng bitmask

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 3, a[] = {10, 20, 30};
    for (int mask = 0; mask < (1 << n); mask++) {
        cout << "{ ";
        for (int i = 0; i < n; i++)
            if (mask >> i & 1) cout << a[i] << " ";
        cout << "}" << endl;
    }
    return 0;
}
```

---

## 2.2 THUẬT TOÁN ĐỆ QUY (Recursion)

**Nhận dạng**: bài toán lớn quy về bài toán *cùng dạng nhưng nhỏ hơn*. Cần **điều kiện dừng** (cơ sở) và **bước đệ quy**.

**Lưu ý**: mỗi lời gọi tốn bộ nhớ stack; đệ quy không nhớ như Fibonacci dễ bị O(2ⁿ).

### Dạng 1: Công thức truy hồi cơ bản (giai thừa, Fibonacci, ƯCLN)

```cpp
#include <iostream>
using namespace std;

long long giaithua(int n) { return n <= 1 ? 1 : n * giaithua(n - 1); }
long long fibo(int n)     { return n <= 1 ? n : fibo(n - 1) + fibo(n - 2); }   // O(2^n)
int ucln(int a, int b)    { return b == 0 ? a : ucln(b, a % b); }               // O(log)

int main() {
    cout << giaithua(10) << " " << fibo(10) << " " << ucln(48, 18) << endl;
    return 0;
}
```

### Dạng 2: Tháp Hà Nội

Chuyển n đĩa từ cọc A sang C qua B: chuyển n-1 đĩa A→B, chuyển đĩa lớn nhất A→C, chuyển n-1 đĩa B→C. Số bước `2ⁿ - 1`.

```cpp
#include <iostream>
using namespace std;

void thapHN(int n, char a, char b, char c) {
    if (n == 0) return;
    thapHN(n - 1, a, c, b);
    cout << "Chuyen dia " << n << " tu " << a << " sang " << c << endl;
    thapHN(n - 1, b, a, c);
}
int main() {
    thapHN(3, 'A', 'B', 'C');
    return 0;
}
```

### Dạng 3: Đệ quy trên chuỗi/số (đảo xâu, tổng chữ số, kiểm tra đối xứng)

```cpp
#include <iostream>
#include <string>
using namespace std;

int tongChuSo(int n) { return n == 0 ? 0 : n % 10 + tongChuSo(n / 10); }
bool doiXung(const string &s, int l, int r) {
    if (l >= r) return true;
    return s[l] == s[r] && doiXung(s, l + 1, r - 1);
}
int main() {
    cout << tongChuSo(12345) << " " << doiXung("abcba", 0, 4) << endl;
    return 0;
}
```

### Dạng 4: Đệ quy có nhớ (memoization) – chuyển O(2ⁿ) thành O(n)

```cpp
#include <iostream>
#include <cstring>
using namespace std;

long long f[100];
long long fibo(int n) {
    if (n <= 1) return n;
    if (f[n] != -1) return f[n];
    return f[n] = fibo(n - 1) + fibo(n - 2);
}
int main() {
    memset(f, -1, sizeof(f));
    cout << fibo(50) << endl;
    return 0;
}
```

---

## 2.3 THUẬT TOÁN QUAY LUI (Backtracking)

**Nhận dạng**: liệt kê/đếm/tìm cấu hình thoả **ràng buộc** mà không có công thức sinh kế tiếp đơn giản (N-Hậu, tô màu, tập con có tổng cho trước, mã đi tuần...).

**Khung chung**:
```
void Try(int i) {
    for (mỗi giá trị v có thể gán cho x[i]) {
        if (chấp nhận được(v)) {
            x[i] = v;  cập nhật trạng thái;
            if (i == n) ghi nhận;
            else Try(i + 1);
            hoàn trạng thái (quay lui);
        }
    }
}
```
**Độ phức tạp**: xấu nhất mũ (2ⁿ, n!), cắt tỉa tốt giảm rất nhiều.

### Dạng 1: Xâu nhị phân và tổ hợp (khung cơ bản)

```cpp
#include <iostream>
using namespace std;

int n = 3, k = 2, x[100];

void inNhiPhan() { for (int i = 1; i <= n; i++) cout << x[i]; cout << endl; }
void nhiphan(int i) {
    for (int v = 0; v <= 1; v++) {
        x[i] = v;
        if (i == n) inNhiPhan(); else nhiphan(i + 1);
    }
}
void tohop(int i) {            // x[i-1] < x[i] <= n-k+i
    for (int v = x[i - 1] + 1; v <= n - k + i; v++) {
        x[i] = v;
        if (i == k) { for (int j = 1; j <= k; j++) cout << x[j] << " "; cout << endl; }
        else tohop(i + 1);
    }
}
int main() {
    nhiphan(1);
    x[0] = 0;
    tohop(1);
    return 0;
}
```

### Dạng 2: Hoán vị (dùng mảng đánh dấu)

```cpp
#include <iostream>
using namespace std;

int n = 3, x[100];
bool daDung[100];

void hoanvi(int i) {
    for (int v = 1; v <= n; v++) {
        if (!daDung[v]) {
            x[i] = v; daDung[v] = true;
            if (i == n) { for (int j = 1; j <= n; j++) cout << x[j] << " "; cout << endl; }
            else hoanvi(i + 1);
            daDung[v] = false;            // quay lui
        }
    }
}
int main() { hoanvi(1); return 0; }
```

### Dạng 3: Bài toán N quân Hậu

Dùng 3 mảng đánh dấu: cột, đường chéo chính (`i - j + n`), đường chéo phụ (`i + j`).

```cpp
#include <iostream>
using namespace std;

int n = 6, x[20], dem = 0;
bool cot[20], cheo1[40], cheo2[40];

void Try(int i) {
    for (int j = 1; j <= n; j++) {
        if (!cot[j] && !cheo1[i - j + n] && !cheo2[i + j]) {
            x[i] = j;
            cot[j] = cheo1[i - j + n] = cheo2[i + j] = true;
            if (i == n) dem++;
            else Try(i + 1);
            cot[j] = cheo1[i - j + n] = cheo2[i + j] = false;
        }
    }
}
int main() {
    Try(1);
    cout << "So nghiem: " << dem << endl;      // n=6 -> 4; n=8 -> 92
    return 0;
}
```

### Dạng 4: Tập con có tổng bằng S (Subset Sum)

```cpp
#include <iostream>
using namespace std;

int n = 5, S = 15, a[] = {0, 3, 34, 4, 12, 5}, x[10], dem = 0;

void Try(int i, int tong) {
    if (tong > S) return;                    // cắt tỉa (do a[i] > 0)
    if (i > n) {
        if (tong == S) {
            dem++;
            for (int j = 1; j <= n; j++) if (x[j]) cout << a[j] << " ";
            cout << endl;
        }
        return;
    }
    x[i] = 1; Try(i + 1, tong + a[i]);       // chọn a[i]
    x[i] = 0; Try(i + 1, tong);              // không chọn
}
int main() { Try(1, 0); cout << "Tong so: " << dem << endl; return 0; }
```

### Dạng 5: Tô màu đồ thị (m màu)

```cpp
#include <iostream>
using namespace std;

int n = 4, m = 3, a[10][10], color[10], dem = 0;

bool ok(int u, int c) {
    for (int v = 1; v <= n; v++) if (a[u][v] && color[v] == c) return false;
    return true;
}
void Try(int u) {
    for (int c = 1; c <= m; c++) {
        if (ok(u, c)) {
            color[u] = c;
            if (u == n) dem++; else Try(u + 1);
            color[u] = 0;
        }
    }
}
int main() {
    int e[][2] = {{1,2},{2,3},{3,4},{4,1},{1,3}};
    for (auto &p : e) a[p[0]][p[1]] = a[p[1]][p[0]] = 1;
    Try(1);
    cout << dem << endl;
    return 0;
}
```

---

## 2.4 THUẬT TOÁN THAM LAM (Greedy)

**Nhận dạng**: bài tối ưu; ở mỗi bước có thể chọn "phương án tốt nhất lúc này" mà không cần xét lại; thường bắt đầu bằng **sắp xếp** theo một tiêu chí.

**Hai điều kiện**: *tính chất lựa chọn tham lam* và *cấu trúc con tối ưu*. Nếu không chứng minh được (hoặc tìm được phản ví dụ) → chuyển sang QHĐ.

**Độ phức tạp**: thường O(n log n) do sắp xếp.

### Dạng 1: Chọn hoạt động (Activity Selection)

Sắp theo thời gian **kết thúc** tăng dần, chọn hoạt động đầu tiên, rồi lần lượt chọn hoạt động có `start ≥ finish` của hoạt động vừa chọn.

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
    int last = -1;
    for (int i = 0; i < n; i++)
        if (h[i].s >= last) { cout << h[i].id << " "; last = h[i].f; }
    cout << endl;                        // 1 2 4 5
    return 0;
}
```

### Dạng 2: Cái túi phân số (Fractional Knapsack)

Sắp theo **giá trị / trọng lượng** giảm dần, lấy nguyên đến khi hết chỗ, đồ cuối lấy một phần.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Do { double w, v; };
bool cmp(Do a, Do b) { return a.v / a.w > b.v / b.w; }

int main() {
    Do d[] = {{10, 60}, {20, 100}, {30, 120}};
    int n = 3; double W = 50, tong = 0;
    sort(d, d + n, cmp);
    for (int i = 0; i < n && W > 0; i++) {
        double lay = min(W, d[i].w);
        tong += lay * d[i].v / d[i].w;
        W -= lay;
    }
    cout << tong << endl;               // 240
    return 0;
}
```

### Dạng 3: Đổi tiền (hệ mệnh giá "chuẩn")

> ⚠️ Chỉ đúng với hệ mệnh giá đặc biệt (1, 5, 10, 25...). Với {1, 3, 4} và S = 6, tham lam cho 4+1+1 (3 tờ) nhưng tối ưu là 3+3 (2 tờ) → phải dùng QHĐ.

```cpp
#include <iostream>
using namespace std;

int main() {
    int menhgia[] = {500, 200, 100, 50, 20, 10, 5, 2, 1}, S = 289, dem = 0;
    for (int m : menhgia) { dem += S / m; S %= m; }
    cout << dem << endl;
    return 0;
}
```

### Dạng 4: Lập lịch công việc có hạn chót và lợi nhuận (Job Sequencing)

Sắp theo lợi nhuận giảm dần; mỗi việc đặt vào ô trống muộn nhất ≤ hạn chót.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Job { int id, deadline, profit; };
bool cmp(Job a, Job b) { return a.profit > b.profit; }

int main() {
    Job j[] = {{1,2,100},{2,1,19},{3,2,27},{4,1,25},{5,3,15}};
    int n = 5, slot[10] = {0}, tong = 0;
    sort(j, j + n, cmp);
    for (int i = 0; i < n; i++)
        for (int t = j[i].deadline; t >= 1; t--)
            if (!slot[t]) { slot[t] = j[i].id; tong += j[i].profit; break; }
    cout << tong << endl;               // 142
    return 0;
}
```

### Dạng 5: Nối dây / Huffman (dùng hàng đợi ưu tiên)

Mỗi lần lấy hai dây ngắn nhất nối lại, chi phí cộng vào tổng.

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
    cout << tong << endl;               // 29
    return 0;
}
```

---

## 2.5 THUẬT TOÁN CHIA ĐỂ TRỊ (Divide and Conquer)

**Nhận dạng**: bài toán chia được thành các bài toán con **độc lập, cùng dạng**; có bước **gộp** kết quả.

**Ba bước**: Chia → Trị (đệ quy) → Gộp. Độ phức tạp qua định lý Master: `T(n) = aT(n/b) + f(n)`.

### Dạng 1: Lũy thừa nhanh O(log n)

> Lỗi hay gặp: viết `power(x,n/2) * power(x,n/2)` gọi đệ quy hai lần → vẫn O(n). Phải lưu vào biến tạm.

```cpp
#include <iostream>
using namespace std;

long long power(long long x, long long n, long long mod) {
    if (n == 0) return 1;
    long long t = power(x, n / 2, mod);
    t = t * t % mod;
    return n % 2 ? t * x % mod : t;
}
int main() {
    cout << power(2, 30, 1000000007) << endl;
    return 0;
}
```

### Dạng 2: Tìm max/min bằng chia đôi

```cpp
#include <iostream>
using namespace std;

int a[] = {5, 2, 9, 1, 7, 3};
int timmax(int l, int r) {
    if (l == r) return a[l];
    int m = (l + r) / 2;
    return max(timmax(l, m), timmax(m + 1, r));
}
int main() { cout << timmax(0, 5) << endl; return 0; }
```

### Dạng 3: Đếm nghịch thế bằng Merge Sort

Cặp (i, j) có i < j nhưng a[i] > a[j]. Khi gộp, nếu lấy phần tử bên phải trước thì mọi phần tử còn lại bên trái đều tạo nghịch thế.

```cpp
#include <iostream>
using namespace std;

int a[] = {8, 4, 2, 1}, tmp[10];
long long dem = 0;

void msort(int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    msort(l, m); msort(m + 1, r);
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) {
        if (a[i] <= a[j]) tmp[k++] = a[i++];
        else { tmp[k++] = a[j++]; dem += m - i + 1; }
    }
    while (i <= m) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (int t = l; t <= r; t++) a[t] = tmp[t];
}
int main() { msort(0, 3); cout << dem << endl; return 0; }   // 6
```

### Dạng 4: Nhân ma trận bằng lũy thừa (Fibonacci O(log n))

```cpp
#include <iostream>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;

struct MT { ll a[2][2]; };
MT nhan(MT x, MT y) {
    MT r = {{{0,0},{0,0}}};
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            for (int k = 0; k < 2; k++)
                r.a[i][j] = (r.a[i][j] + x.a[i][k] * y.a[k][j]) % MOD;
    return r;
}
MT luythua(MT x, ll n) {
    if (n == 1) return x;
    MT t = luythua(x, n / 2);
    t = nhan(t, t);
    return n % 2 ? nhan(t, x) : t;
}
int main() {
    MT f = {{{1,1},{1,0}}};
    cout << luythua(f, 50).a[0][1] << endl;     // F(50) mod 1e9+7
    return 0;
}
```

---

## 2.6 THUẬT TOÁN NHÁNH CẬN (Branch and Bound)

**Nhận dạng**: bài tối ưu tổ hợp (cái túi 0/1, người du lịch TSP, phân công...) mà quay lui thuần tuý quá chậm. Ý tưởng: quay lui + **hàm cận** để cắt nhánh không thể tốt hơn kỷ lục hiện tại.

- Bài **max**: cận *trên* ≤ kỷ lục → cắt.
- Bài **min**: cận *dưới* ≥ kỷ lục → cắt.
- Cận càng sát giá trị thật → cắt càng nhiều (đánh đổi: tính cận tốn thời gian).

### Dạng 1: Cái túi 0/1 (cận trên = nghiệm tham lam phân số)

Sắp đồ vật theo đơn giá giảm dần; cận trên = giá trị hiện tại + phần còn lại lấp theo kiểu cái túi phân số.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Do { int w, v; };
Do d[20];
int n = 4, W = 8, best = 0;

bool cmp(Do a, Do b) { return (double)a.v / a.w > (double)b.v / b.w; }

double canTren(int i, int w, int v) {
    double r = v;
    for (; i < n && w > 0; i++) {
        int lay = min(w, d[i].w);
        r += (double)lay * d[i].v / d[i].w;
        w -= lay;
    }
    return r;
}
void Try(int i, int w, int v) {
    best = max(best, v);
    if (i == n) return;
    if (canTren(i, w, v) <= best) return;                  // cắt tỉa
    if (d[i].w <= w) Try(i + 1, w - d[i].w, v + d[i].v);   // chọn
    Try(i + 1, w, v);                                      // không chọn
}
int main() {
    Do t[] = {{2,3},{3,4},{4,5},{5,6}};
    for (int i = 0; i < n; i++) d[i] = t[i];
    sort(d, d + n, cmp);
    Try(0, W, 0);
    cout << best << endl;                                  // 10
    return 0;
}
```

### Dạng 2: Người du lịch (TSP) – cận dưới = chi phí hiện tại + (số cạnh còn lại × cạnh nhỏ nhất)

```cpp
#include <iostream>
#include <climits>
using namespace std;

int n = 4, c[10][10] = {              // đánh số thành phố từ 1 (hàng/cột 0 bỏ trống)
    {0,  0,  0,  0,  0},
    {0,  0, 10, 15, 20},
    {0, 10,  0, 35, 25},
    {0, 15, 35,  0, 30},
    {0, 20, 25, 30,  0}};
int x[10], best = INT_MAX, cmin = INT_MAX;
bool daTham[10];

void Try(int i, int cost) {
    if (cost + (n - i + 1) * cmin >= best) return;         // cận dưới
    for (int v = 2; v <= n; v++) {
        if (!daTham[v]) {
            x[i] = v; daTham[v] = true;
            if (i == n) best = min(best, cost + c[x[i-1]][v] + c[v][1]);
            else Try(i + 1, cost + c[x[i-1]][v]);
            daTham[v] = false;
        }
    }
}
int main() {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) if (i != j) cmin = min(cmin, c[i][j]);
    x[1] = 1; daTham[1] = true;
    Try(2, 0);
    cout << best << endl;                                  // 80
    return 0;
}
```

---
## 2.7 QUY HOẠCH ĐỘNG (Dynamic Programming)

**Nhận dạng**: bài tối ưu/đếm có **bài toán con gối nhau** (cùng một trạng thái bị tính lại nhiều lần) và **cấu trúc con tối ưu**.

**Quy trình 5 bước**: (1) định nghĩa trạng thái `F[...]` → (2) công thức truy hồi → (3) cơ sở → (4) thứ tự tính → (5) truy vết (nếu cần in nghiệm).

**Độ phức tạp**: (số trạng thái) × (chi phí chuyển trạng thái).

### Dạng 1: Phân tích số n thành tổng (đếm cách chia)

`F[m][v]` = số cách chia v thành tổng các số ≤ m. `F[m][v] = F[m-1][v] + (m ≤ v ? F[m][v-m] : 0)`; `F[0][0] = 1`.

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 5;
    long long F[100][100] = {};
    F[0][0] = 1;
    for (int m = 1; m <= n; m++)
        for (int v = 0; v <= n; v++) {
            F[m][v] = F[m - 1][v];
            if (m <= v) F[m][v] += F[m][v - m];
        }
    cout << F[n][n] << endl;                // 7
    return 0;
}
```

### Dạng 2: Cái túi 0/1 (có truy vết)

`F[i][w] = max(F[i-1][w], F[i-1][w - a[i]] + c[i])`. Độ phức tạp O(n·W).

```cpp
#include <iostream>
using namespace std;

int n = 4, B = 8, A[] = {0, 2, 3, 4, 5}, C[] = {0, 3, 4, 5, 6}, F[20][100];

int main() {
    for (int i = 1; i <= n; i++)
        for (int w = 0; w <= B; w++) {
            F[i][w] = F[i - 1][w];
            if (w >= A[i]) F[i][w] = max(F[i][w], F[i - 1][w - A[i]] + C[i]);
        }
    cout << "Gia tri max: " << F[n][B] << endl;
    // Truy vết
    int w = B;
    for (int i = n; i >= 1; i--)
        if (F[i][w] != F[i - 1][w]) { cout << "Chon do vat " << i << endl; w -= A[i]; }
    return 0;
}
```

**Tối ưu bộ nhớ** (mảng 1 chiều, duyệt `w` giảm dần):
```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n = 4, B = 8, A[] = {0, 2, 3, 4, 5}, C[] = {0, 3, 4, 5, 6}, f[100] = {};
    for (int i = 1; i <= n; i++)
        for (int w = B; w >= A[i]; w--)      // giảm dần: mỗi đồ vật chỉ dùng 1 lần
            f[w] = max(f[w], f[w - A[i]] + C[i]);
    cout << f[B] << endl;                    // 10
    return 0;
}
```

### Dạng 3: Dãy con tăng dài nhất (LIS)

`L[i]` = độ dài dãy con tăng dài nhất kết thúc tại i. O(n²) (có bản O(n log n) bằng `lower_bound`).

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int a[] = {10, 9, 2, 5, 3, 7, 101, 18}, n = 8;

    // O(n^2)
    int L[100], kq = 0;
    for (int i = 0; i < n; i++) {
        L[i] = 1;
        for (int j = 0; j < i; j++) if (a[j] < a[i]) L[i] = max(L[i], L[j] + 1);
        kq = max(kq, L[i]);
    }
    cout << kq << endl;                     // 4

    // O(n log n)
    vector<int> t;
    for (int i = 0; i < n; i++) {
        auto it = lower_bound(t.begin(), t.end(), a[i]);
        if (it == t.end()) t.push_back(a[i]); else *it = a[i];
    }
    cout << t.size() << endl;               // 4
    return 0;
}
```

### Dạng 4: Dãy con chung dài nhất (LCS)

`F[i][j] = F[i-1][j-1] + 1` nếu `a[i]==b[j]`, ngược lại `max(F[i-1][j], F[i][j-1])`.

```cpp
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int F[100][100];
int main() {
    string a = "ABCBDAB", b = "BDCABA";
    int n = a.size(), m = b.size();
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            F[i][j] = a[i-1] == b[j-1] ? F[i-1][j-1] + 1 : max(F[i-1][j], F[i][j-1]);
    cout << F[n][m] << endl;                // 4

    string s;                               // truy vết
    for (int i = n, j = m; i > 0 && j > 0;) {
        if (a[i-1] == b[j-1]) { s = a[i-1] + s; i--; j--; }
        else if (F[i-1][j] >= F[i][j-1]) i--;
        else j--;
    }
    cout << s << endl;
    return 0;
}
```

### Dạng 5: Khoảng cách chỉnh sửa (Edit Distance)

`F[i][j]` = số thao tác tối thiểu biến `a[1..i]` thành `b[1..j]` (thêm, xoá, thay).

```cpp
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int F[100][100];
int main() {
    string a = "kitten", b = "sitting";
    int n = a.size(), m = b.size();
    for (int i = 0; i <= n; i++) F[i][0] = i;
    for (int j = 0; j <= m; j++) F[0][j] = j;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            F[i][j] = min({F[i-1][j] + 1, F[i][j-1] + 1,
                           F[i-1][j-1] + (a[i-1] != b[j-1])});
    cout << F[n][m] << endl;                // 3
    return 0;
}
```

### Dạng 6: Đổi tiền (ít tờ nhất & đếm số cách)

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int c[] = {1, 3, 4}, k = 3, S = 6;
    int INF = 1e9, F[100], G[100] = {};

    // Ít tờ nhất
    F[0] = 0;
    for (int s = 1; s <= S; s++) {
        F[s] = INF;
        for (int i = 0; i < k; i++)
            if (s >= c[i] && F[s - c[i]] != INF) F[s] = min(F[s], F[s - c[i]] + 1);
    }
    cout << F[S] << endl;                   // 2 (3+3)

    // Số cách (không phân biệt thứ tự): duyệt mệnh giá ở vòng ngoài
    G[0] = 1;
    for (int i = 0; i < k; i++)
        for (int s = c[i]; s <= S; s++) G[s] += G[s - c[i]];
    cout << G[S] << endl;                   // 4
    return 0;
}
```

### Dạng 7: Dãy con liên tiếp có tổng lớn nhất (Kadane)

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4}, n = 9;
    int cur = a[0], best = a[0];
    for (int i = 1; i < n; i++) {
        cur = max(a[i], cur + a[i]);
        best = max(best, cur);
    }
    cout << best << endl;                   // 6
    return 0;
}
```

### Dạng 8: Đường đi trên lưới (tổng nhỏ nhất, đếm đường)

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a[3][3] = {{1,3,1},{1,5,1},{4,2,1}}, n = 3, m = 3, F[3][3];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (i == 0 && j == 0) F[i][j] = a[i][j];
            else if (i == 0) F[i][j] = F[i][j-1] + a[i][j];
            else if (j == 0) F[i][j] = F[i-1][j] + a[i][j];
            else F[i][j] = min(F[i-1][j], F[i][j-1]) + a[i][j];
        }
    cout << F[n-1][m-1] << endl;            // 7
    return 0;
}
```

---

# CHƯƠNG 3. SẮP XẾP VÀ TÌM KIẾM

## 3.1 Bảng so sánh các thuật toán sắp xếp

| Thuật toán | Tốt nhất | Trung bình | Xấu nhất | Bộ nhớ phụ | Ổn định |
|---|---|---|---|---|---|
| Selection | O(n²) | O(n²) | O(n²) | O(1) | Không |
| Insertion | O(n) | O(n²) | O(n²) | O(1) | Có |
| Bubble | O(n) (có cờ) | O(n²) | O(n²) | O(1) | Có |
| Quick | O(n log n) | O(n log n) | O(n²) | O(log n) | Không |
| Merge | O(n log n) | O(n log n) | O(n log n) | O(n) | Có |
| Heap | O(n log n) | O(n log n) | O(n log n) | O(1) | Không |
| Counting | O(n + k) | O(n + k) | O(n + k) | O(k) | Có |

## 3.2 Các thuật toán sắp xếp đơn giản – O(n²)

### Selection Sort (chọn phần tử nhỏ nhất đặt vào đầu)

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int vt = i;
        for (int j = i + 1; j < n; j++) if (a[j] < a[vt]) vt = j;
        swap(a[i], a[vt]);
    }
}
int main() {
    int a[] = {64, 25, 12, 22, 11}, n = 5;
    selectionSort(a, n);
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    return 0;
}
```

### Insertion Sort (chèn phần tử vào đoạn đã sắp)

```cpp
#include <iostream>
using namespace std;

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int x = a[i], j = i - 1;
        while (j >= 0 && a[j] > x) { a[j + 1] = a[j]; j--; }
        a[j + 1] = x;
    }
}
int main() {
    int a[] = {12, 11, 13, 5, 6}, n = 5;
    insertionSort(a, n);
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    return 0;
}
```

### Bubble Sort (đổi chỗ cặp kề ngược thứ tự, có cờ dừng sớm)

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool doi = false;
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1]) { swap(a[j], a[j + 1]); doi = true; }
        if (!doi) break;
    }
}
int main() {
    int a[] = {5, 1, 4, 2, 8}, n = 5;
    bubbleSort(a, n);
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    return 0;
}
```

## 3.3 Sắp xếp nhanh – O(n log n)

### Quick Sort (chia theo phần tử chốt – Hoare)

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

void quickSort(int a[], int l, int r) {
    if (l >= r) return;
    int p = a[(l + r) / 2], i = l, j = r;
    while (i <= j) {
        while (a[i] < p) i++;
        while (a[j] > p) j--;
        if (i <= j) { swap(a[i], a[j]); i++; j--; }
    }
    quickSort(a, l, j);
    quickSort(a, i, r);
}
int main() {
    int a[] = {10, 7, 8, 9, 1, 5}, n = 6;
    quickSort(a, 0, n - 1);
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    return 0;
}
```
> Chọn chốt ở giữa/ngẫu nhiên để tránh O(n²) với mảng đã sắp.

### Merge Sort

```cpp
#include <iostream>
using namespace std;

int tmp[100];
void mergeSort(int a[], int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    mergeSort(a, l, m); mergeSort(a, m + 1, r);
    int i = l, j = m + 1, k = l;
    while (i <= m && j <= r) tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];   // <= để ổn định
    while (i <= m) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    for (k = l; k <= r; k++) a[k] = tmp[k];
}
int main() {
    int a[] = {38, 27, 43, 3, 9, 82, 10}, n = 7;
    mergeSort(a, 0, n - 1);
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    return 0;
}
```

### Heap Sort

Xây max-heap, rồi lần lượt đưa gốc về cuối mảng.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

void heapify(int a[], int n, int i) {
    int lon = i, l = 2 * i + 1, r = 2 * i + 2;
    if (l < n && a[l] > a[lon]) lon = l;
    if (r < n && a[r] > a[lon]) lon = r;
    if (lon != i) { swap(a[i], a[lon]); heapify(a, n, lon); }
}
void heapSort(int a[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) heapify(a, n, i);    // xây heap O(n)
    for (int i = n - 1; i > 0; i--) { swap(a[0], a[i]); heapify(a, i, 0); }
}
int main() {
    int a[] = {12, 11, 13, 5, 6, 7}, n = 6;
    heapSort(a, n);
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    return 0;
}
```

### Counting Sort (khoá nguyên nhỏ)

```cpp
#include <iostream>
using namespace std;

int main() {
    int a[] = {4, 2, 2, 8, 3, 3, 1}, n = 7, cnt[10] = {};
    for (int i = 0; i < n; i++) cnt[a[i]]++;
    for (int v = 0; v < 10; v++)
        for (int k = 0; k < cnt[v]; k++) cout << v << " ";
    return 0;
}
```

### Sắp xếp bằng STL với comparator tuỳ biến

> Comparator phải thoả *strict weak ordering*: dùng `<` hoặc `>`, **không** dùng `<=` (có thể crash).

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct SV { string ten; double diem; };
bool cmp(const SV &a, const SV &b) {
    if (a.diem != b.diem) return a.diem > b.diem;      // điểm giảm dần
    return a.ten < b.ten;                              // trùng điểm: tên tăng dần
}
int main() {
    SV s[] = {{"An", 8.0}, {"Binh", 9.5}, {"Chi", 8.0}};
    sort(s, s + 3, cmp);
    for (auto &x : s) cout << x.ten << " " << x.diem << endl;
    return 0;
}
```

## 3.4 Các thuật toán tìm kiếm

| Thuật toán | Điều kiện | Độ phức tạp |
|---|---|---|
| Tuyến tính | không | O(n) |
| Nhị phân | mảng đã sắp | O(log n) |
| Nội suy | đã sắp, phân bố đều | O(log log n) TB, O(n) xấu nhất |
| Jump | đã sắp | O(√n) |

### Tìm kiếm tuyến tính và nhị phân

```cpp
#include <iostream>
using namespace std;

int tuyenTinh(int a[], int n, int x) {
    for (int i = 0; i < n; i++) if (a[i] == x) return i;
    return -1;
}
int nhiPhan(int a[], int n, int x) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;                // tránh tràn số
        if (a[m] == x) return m;
        if (a[m] < x) l = m + 1; else r = m - 1;
    }
    return -1;
}
int main() {
    int a[] = {2, 3, 4, 10, 40}, n = 5;
    cout << tuyenTinh(a, n, 10) << " " << nhiPhan(a, n, 10) << endl;
    return 0;
}
```

### Tìm kiếm nội suy và Jump Search

```cpp
#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

int noiSuy(int a[], int n, int x) {
    int l = 0, r = n - 1;
    while (l <= r && x >= a[l] && x <= a[r]) {
        if (a[l] == a[r]) return a[l] == x ? l : -1;
        int pos = l + (long long)(x - a[l]) * (r - l) / (a[r] - a[l]);
        if (a[pos] == x) return pos;
        if (a[pos] < x) l = pos + 1; else r = pos - 1;
    }
    return -1;
}
int jump(int a[], int n, int x) {
    int step = sqrt(n), prev = 0;
    while (a[min(step, n) - 1] < x) {
        prev = step; step += sqrt(n);
        if (prev >= n) return -1;
    }
    for (int i = prev; i < min(step, n); i++) if (a[i] == x) return i;
    return -1;
}
int main() {
    int a[] = {10, 12, 13, 16, 18, 19, 20, 21, 22, 23, 24, 33, 35, 42, 47}, n = 15;
    cout << noiSuy(a, n, 18) << " " << jump(a, n, 18) << endl;
    return 0;
}
```

### Dạng nâng cao: chặt nhị phân trên kết quả & lower/upper_bound

**Nhận dạng**: "tìm giá trị nhỏ nhất/lớn nhất thoả điều kiện" mà điều kiện có tính **đơn điệu** (sai…sai…đúng…đúng).

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a[] = {1, 2, 4, 4, 4, 7, 9}, n = 7;
    // số lần xuất hiện của 4
    cout << upper_bound(a, a + n, 4) - lower_bound(a, a + n, 4) << endl;   // 3

    // Chặt nhị phân trên đáp số: căn bậc hai nguyên của x
    long long x = 1000000, l = 0, r = 1000000, kq = 0;
    while (l <= r) {
        long long m = (l + r) / 2;
        if (m * m <= x) { kq = m; l = m + 1; } else r = m - 1;
    }
    cout << kq << endl;                                                    // 1000
    return 0;
}
```

---
# CHƯƠNG 4. DANH SÁCH LIÊN KẾT, NGĂN XẾP, HÀNG ĐỢI

## 4.1 Danh sách liên kết đơn (Singly Linked List)

| Thao tác | Độ phức tạp |
|---|---|
| Thêm đầu | O(1) |
| Thêm cuối (có con trỏ `tail`) | O(1), không có `tail` O(n) |
| Thêm/xoá sau một nút cho trước | O(1) |
| Tìm kiếm, xoá theo giá trị | O(n) |
| Truy cập phần tử thứ k | O(k) |

### Dạng 1: Các thao tác cơ bản (thêm, duyệt, tìm, xoá, đảo ngược)

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *next; };

Node *taoNode(int x) { Node *p = new Node; p->data = x; p->next = NULL; return p; }

void themDau(Node *&head, int x) { Node *p = taoNode(x); p->next = head; head = p; }
void themCuoi(Node *&head, int x) {
    Node *p = taoNode(x);
    if (!head) { head = p; return; }
    Node *q = head;
    while (q->next) q = q->next;
    q->next = p;
}
void in(Node *head) {
    for (Node *p = head; p; p = p->next) cout << p->data << " ";
    cout << endl;
}
Node *tim(Node *head, int x) {
    while (head && head->data != x) head = head->next;
    return head;
}
void xoaGiaTri(Node *&head, int x) {            // xoá nút đầu tiên có giá trị x
    if (!head) return;
    if (head->data == x) { Node *t = head; head = head->next; delete t; return; }
    Node *q = head;
    while (q->next && q->next->data != x) q = q->next;
    if (q->next) { Node *t = q->next; q->next = t->next; delete t; }
}
void daoNguoc(Node *&head) {
    Node *prev = NULL, *cur = head;
    while (cur) { Node *nxt = cur->next; cur->next = prev; prev = cur; cur = nxt; }
    head = prev;
}
int main() {
    Node *head = NULL;
    themCuoi(head, 1); themCuoi(head, 2); themCuoi(head, 3); themDau(head, 0);
    in(head);                       // 0 1 2 3
    xoaGiaTri(head, 2); in(head);   // 0 1 3
    daoNguoc(head);     in(head);   // 3 1 0
    cout << (tim(head, 1) != NULL) << endl;
    return 0;
}
```

### Dạng 2: Bài kinh điển trên DSLK (nút giữa, phát hiện chu trình, trộn hai danh sách đã sắp)

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *next; };
Node *taoNode(int x) { Node *p = new Node; p->data = x; p->next = NULL; return p; }
void themCuoi(Node *&h, int x) {
    Node *p = taoNode(x);
    if (!h) { h = p; return; }
    Node *q = h; while (q->next) q = q->next; q->next = p;
}
void in(Node *h) { for (; h; h = h->next) cout << h->data << " "; cout << endl; }

// Hai con trỏ nhanh/chậm
Node *nutGiua(Node *h) {
    Node *slow = h, *fast = h;
    while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
    return slow;
}
bool coChuTrinh(Node *h) {
    Node *slow = h, *fast = h;
    while (fast && fast->next) {
        slow = slow->next; fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}
Node *tron(Node *a, Node *b) {
    Node dummy; dummy.next = NULL; Node *t = &dummy;
    while (a && b) {
        if (a->data <= b->data) { t->next = a; a = a->next; }
        else { t->next = b; b = b->next; }
        t = t->next;
    }
    t->next = a ? a : b;
    return dummy.next;
}
int main() {
    Node *a = NULL, *b = NULL;
    for (int x : {1, 3, 5, 7}) themCuoi(a, x);
    for (int x : {2, 4, 6}) themCuoi(b, x);
    cout << nutGiua(a)->data << " " << coChuTrinh(a) << endl;   // 5 0
    in(tron(a, b));                                             // 1 2 3 4 5 6 7
    return 0;
}
```

## 4.2 Danh sách liên kết kép (Doubly Linked List)

Mỗi nút có `prev` và `next` → xoá một nút cho trước O(1), duyệt hai chiều.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *prev, *next; };
Node *head = NULL, *tail = NULL;

void themCuoi(int x) {
    Node *p = new Node{x, tail, NULL};
    if (tail) tail->next = p; else head = p;
    tail = p;
}
void themDau(int x) {
    Node *p = new Node{x, NULL, head};
    if (head) head->prev = p; else tail = p;
    head = p;
}
void xoaNut(Node *p) {                          // O(1)
    if (p->prev) p->prev->next = p->next; else head = p->next;
    if (p->next) p->next->prev = p->prev; else tail = p->prev;
    delete p;
}
void inXuoi() { for (Node *p = head; p; p = p->next) cout << p->data << " "; cout << endl; }
void inNguoc() { for (Node *p = tail; p; p = p->prev) cout << p->data << " "; cout << endl; }

int main() {
    themCuoi(1); themCuoi(2); themCuoi(3); themDau(0);
    inXuoi();                       // 0 1 2 3
    xoaNut(head->next->next);       // xoá nút 2
    inXuoi(); inNguoc();            // 0 1 3 / 3 1 0
    return 0;
}
```

Bản STL: `list<int>` (`push_back`, `push_front`, `insert`, `erase`, `sort`, `reverse`).

## 4.3 Ngăn xếp (Stack – LIFO)

Mọi thao tác `push`, `pop`, `top` đều O(1).

### Dạng 1: Cài đặt bằng mảng

```cpp
#include <iostream>
using namespace std;

const int MAXN = 1000;
int st[MAXN], top = -1;

bool rong() { return top == -1; }
bool day()  { return top == MAXN - 1; }
void push(int x) { if (!day()) st[++top] = x; }
int  pop()  { return st[top--]; }
int  peek() { return st[top]; }

int main() {
    push(1); push(2); push(3);
    while (!rong()) cout << pop() << " ";       // 3 2 1
    return 0;
}
```

### Dạng 2: Kiểm tra dãy ngoặc hợp lệ

```cpp
#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool hopLe(const string &s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') st.push(c);
        else if (c == ')' || c == ']' || c == '}') {
            if (st.empty()) return false;
            char t = st.top(); st.pop();
            if ((c == ')' && t != '(') || (c == ']' && t != '[') || (c == '}' && t != '{'))
                return false;
        }
    }
    return st.empty();
}
int main() {
    cout << hopLe("{[()]}") << hopLe("([)]") << endl;       // 10
    return 0;
}
```

### Dạng 3: Chuyển biểu thức trung tố → hậu tố, và tính giá trị hậu tố

Thuật toán (Shunting-yard): toán hạng → xuất; `(` → đẩy; `)` → pop đến `(`; toán tử → pop các toán tử có độ ưu tiên ≥ rồi đẩy vào.

```cpp
#include <iostream>
#include <stack>
#include <string>
#include <sstream>
using namespace std;

int uutien(char c) {
    if (c == '+' || c == '-') return 1;
    if (c == '*' || c == '/') return 2;
    if (c == '^') return 3;
    return 0;
}
string trungToSangHauTo(const string &s) {
    string out; stack<char> st;
    for (char c : s) {
        if (c == ' ') continue;
        if (isalnum(c)) out += c;
        else if (c == '(') st.push(c);
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') { out += st.top(); st.pop(); }
            st.pop();
        } else {
            while (!st.empty() && uutien(st.top()) >= uutien(c)) { out += st.top(); st.pop(); }
            st.push(c);
        }
    }
    while (!st.empty()) { out += st.top(); st.pop(); }
    return out;
}
int tinhHauTo(const string &s) {                // toán hạng 1 chữ số
    stack<int> st;
    for (char c : s) {
        if (isdigit(c)) st.push(c - '0');
        else {
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();
            if (c == '+') st.push(a + b);
            else if (c == '-') st.push(a - b);
            else if (c == '*') st.push(a * b);
            else st.push(a / b);
        }
    }
    return st.top();
}
int main() {
    string h = trungToSangHauTo("(2+3)*4-6/2");
    cout << h << " = " << tinhHauTo(h) << endl;             // 23+4*62/- = 17
    return 0;
}
```

### Dạng 4: Phần tử lớn hơn kế tiếp (Monotonic Stack) – O(n)

```cpp
#include <iostream>
#include <stack>
using namespace std;

int main() {
    int a[] = {4, 5, 2, 25}, n = 4, kq[10];
    stack<int> st;                              // lưu chỉ số
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && a[st.top()] <= a[i]) st.pop();
        kq[i] = st.empty() ? -1 : a[st.top()];
        st.push(i);
    }
    for (int i = 0; i < n; i++) cout << kq[i] << " ";       // 5 25 25 -1
    return 0;
}
```

### Dạng 5: Hình chữ nhật lớn nhất trong biểu đồ cột (Histogram)

```cpp
#include <iostream>
#include <stack>
using namespace std;

int main() {
    int h[] = {2, 1, 5, 6, 2, 3, 0}, n = 7;     // thêm cột 0 ở cuối làm lính canh
    stack<int> st; long long best = 0;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && h[st.top()] >= h[i]) {
            int cao = h[st.top()]; st.pop();
            int rong = st.empty() ? i : i - st.top() - 1;
            best = max(best, (long long)cao * rong);
        }
        st.push(i);
    }
    cout << best << endl;                       // 10
    return 0;
}
```

## 4.4 Hàng đợi (Queue – FIFO)

### Dạng 1: Hàng đợi vòng bằng mảng

Dùng `% MAXN` để tái sử dụng ô trống; dùng biến `sz` để phân biệt đầy/rỗng.

```cpp
#include <iostream>
using namespace std;

const int MAXN = 5;
int q[MAXN], front_ = 0, rear_ = 0, sz = 0;

bool push(int x) {
    if (sz == MAXN) return false;
    q[rear_] = x; rear_ = (rear_ + 1) % MAXN; sz++;
    return true;
}
int pop() {
    int x = q[front_]; front_ = (front_ + 1) % MAXN; sz--;
    return x;
}
int main() {
    for (int i = 1; i <= 5; i++) push(i);
    int x = pop(); int y = pop();               // tách riêng: thứ tự tính toán của << không đảm bảo
    cout << x << y << endl;                     // 12
    push(6); push(7);
    while (sz) cout << pop() << " ";            // 3 4 5 6 7
    return 0;
}
```

### Dạng 2: Hàng đợi hai đầu (deque) & cửa sổ trượt lớn nhất – O(n)

```cpp
#include <iostream>
#include <deque>
using namespace std;

int main() {
    int a[] = {1, 3, -1, -3, 5, 3, 6, 7}, n = 8, k = 3;
    deque<int> dq;                              // chỉ số, giá trị giảm dần
    for (int i = 0; i < n; i++) {
        while (!dq.empty() && dq.front() <= i - k) dq.pop_front();
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();
        dq.push_back(i);
        if (i >= k - 1) cout << a[dq.front()] << " ";   // 3 3 5 5 6 7
    }
    return 0;
}
```

### Dạng 3: Hàng đợi ưu tiên (priority_queue)

```cpp
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    priority_queue<int> maxHeap;                                // lớn nhất ở đỉnh
    priority_queue<int, vector<int>, greater<int>> minHeap;     // nhỏ nhất ở đỉnh
    for (int x : {5, 1, 8, 3}) { maxHeap.push(x); minHeap.push(x); }
    cout << maxHeap.top() << " " << minHeap.top() << endl;      // 8 1
    return 0;
}
```

### Dạng 4: Mô phỏng (Josephus) bằng queue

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
        q.pop();                                // loại người thứ k
    }
    cout << q.front() << endl;                  // 4
    return 0;
}
```

---

# CHƯƠNG 5. CÂY NHỊ PHÂN

## 5.1 Kiến thức cần nhớ

- Cây nhị phân có `n` nút → có `n - 1` cạnh; độ cao h có tối đa `2^(h+1) - 1` nút (gốc có độ cao 0).
- Cây đầy đủ/hoàn chỉnh biểu diễn bằng mảng: nút `i` → con trái `2i + 1`, con phải `2i + 2` (đánh số từ 0).
- Duyệt: **NLR** (tiền thứ tự), **LNR** (trung thứ tự), **LRN** (hậu thứ tự), duyệt **theo mức** (BFS dùng queue).

## 5.2 Cây nhị phân – các dạng bài thường gặp

### Dạng 1: Dựng cây, ba phép duyệt đệ quy và duyệt theo mức

```cpp
#include <iostream>
#include <queue>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *taoNode(int x) { return new Node{x, NULL, NULL}; }

void NLR(Node *r) { if (r) { cout << r->data << " "; NLR(r->left); NLR(r->right); } }
void LNR(Node *r) { if (r) { LNR(r->left); cout << r->data << " "; LNR(r->right); } }
void LRN(Node *r) { if (r) { LRN(r->left); LRN(r->right); cout << r->data << " "; } }
void theoMuc(Node *r) {
    if (!r) return;
    queue<Node *> q; q.push(r);
    while (!q.empty()) {
        Node *p = q.front(); q.pop();
        cout << p->data << " ";
        if (p->left) q.push(p->left);
        if (p->right) q.push(p->right);
    }
}
int main() {
    Node *r = taoNode(1);
    r->left = taoNode(2); r->right = taoNode(3);
    r->left->left = taoNode(4); r->left->right = taoNode(5);
    NLR(r); cout << endl;      // 1 2 4 5 3
    LNR(r); cout << endl;      // 4 2 5 1 3
    LRN(r); cout << endl;      // 4 5 2 3 1
    theoMuc(r); cout << endl;  // 1 2 3 4 5
    return 0;
}
```

### Dạng 2: Đếm nút, đếm lá, chiều cao, tổng, kiểm tra cây cân bằng, đường kính

```cpp
#include <iostream>
#include <algorithm>
#include <cstdlib>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *taoNode(int x) { return new Node{x, NULL, NULL}; }

int demNut(Node *r)  { return r ? 1 + demNut(r->left) + demNut(r->right) : 0; }
int demLa(Node *r)   { if (!r) return 0; if (!r->left && !r->right) return 1; return demLa(r->left) + demLa(r->right); }
int cao(Node *r)     { return r ? 1 + max(cao(r->left), cao(r->right)) : 0; }   // đếm theo số nút
int tong(Node *r)    { return r ? r->data + tong(r->left) + tong(r->right) : 0; }

bool canBang(Node *r) {
    if (!r) return true;
    return abs(cao(r->left) - cao(r->right)) <= 1 && canBang(r->left) && canBang(r->right);
}
int duongKinh(Node *r, int &kq) {               // số nút trên đường đi dài nhất
    if (!r) return 0;
    int l = duongKinh(r->left, kq), p = duongKinh(r->right, kq);
    kq = max(kq, l + p + 1);
    return 1 + max(l, p);
}
int main() {
    Node *r = taoNode(1);
    r->left = taoNode(2); r->right = taoNode(3);
    r->left->left = taoNode(4); r->left->right = taoNode(5);
    int dk = 0; duongKinh(r, dk);
    cout << demNut(r) << " " << demLa(r) << " " << cao(r) << " " << tong(r)
         << " " << canBang(r) << " " << dk << endl;       // 5 3 3 15 1 4
    return 0;
}
```

### Dạng 3: Dựng cây từ hai phép duyệt (NLR + LNR)

NLR cho gốc; tìm gốc trong LNR để chia thành cây con trái/phải.

```cpp
#include <iostream>
using namespace std;

struct Node { int data; Node *left, *right; };
int nlr[] = {1, 2, 4, 5, 3}, lnr[] = {4, 2, 5, 1, 3}, idx = 0;

Node *dung(int l, int r) {
    if (l > r) return NULL;
    Node *p = new Node{nlr[idx++], NULL, NULL};
    int m = l; while (lnr[m] != p->data) m++;
    p->left = dung(l, m - 1);
    p->right = dung(m + 1, r);
    return p;
}
void LRN(Node *r) { if (r) { LRN(r->left); LRN(r->right); cout << r->data << " "; } }
int main() { LRN(dung(0, 4)); return 0; }                   // 4 5 2 3 1
```

### Dạng 4: Duyệt không đệ quy bằng stack (LNR)

```cpp
#include <iostream>
#include <stack>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *taoNode(int x) { return new Node{x, NULL, NULL}; }

void LNRkhongDeQuy(Node *r) {
    stack<Node *> st; Node *p = r;
    while (p || !st.empty()) {
        while (p) { st.push(p); p = p->left; }
        p = st.top(); st.pop();
        cout << p->data << " ";
        p = p->right;
    }
}
int main() {
    Node *r = taoNode(2); r->left = taoNode(1); r->right = taoNode(3);
    LNRkhongDeQuy(r);                                        // 1 2 3
    return 0;
}
```

## 5.3 Cây nhị phân tìm kiếm (BST)

**Tính chất**: với mọi nút, giá trị cây con trái < nút < giá trị cây con phải ⇒ duyệt **LNR cho dãy tăng dần**.

**Độ phức tạp** thêm/tìm/xoá: O(h) — trung bình O(log n), xấu nhất O(n) khi cây suy biến thành danh sách (chèn dãy đã sắp).

### Dạng 1: Thêm, tìm, xoá (3 trường hợp), min/max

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
        if (!r->left)  { Node *t = r->right; delete r; return t; }   // 0 hoặc 1 con (phải)
        if (!r->right) { Node *t = r->left;  delete r; return t; }   // 1 con (trái)
        Node *k = minNode(r->right);        // 2 con: thay bằng nút nhỏ nhất bên phải
        r->data = k->data;
        r->right = xoa(r->right, k->data);
    }
    return r;
}
void LNR(Node *r) { if (r) { LNR(r->left); cout << r->data << " "; LNR(r->right); } }

int main() {
    Node *r = NULL;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) r = them(r, x);
    LNR(r); cout << endl;                       // 20 30 40 50 60 70 80
    r = xoa(r, 50);
    LNR(r); cout << endl;                       // 20 30 40 60 70 80
    cout << minNode(r)->data << " " << maxNode(r)->data << " " << (tim(r, 60) != NULL) << endl;
    return 0;
}
```

### Dạng 2: Các bài hay gặp – kiểm tra BST, tìm tổ tiên chung gần nhất (LCA), phần tử nhỏ thứ k

```cpp
#include <iostream>
#include <climits>
using namespace std;

struct Node { int data; Node *left, *right; };
Node *them(Node *r, int x) {
    if (!r) return new Node{x, NULL, NULL};
    if (x < r->data) r->left = them(r->left, x); else r->right = them(r->right, x);
    return r;
}
bool laBST(Node *r, long long lo, long long hi) {
    if (!r) return true;
    if (r->data <= lo || r->data >= hi) return false;
    return laBST(r->left, lo, r->data) && laBST(r->right, r->data, hi);
}
Node *LCA(Node *r, int a, int b) {              // BST: đi xuống đến khi a, b tách hai nhánh
    while (r) {
        if (a < r->data && b < r->data) r = r->left;
        else if (a > r->data && b > r->data) r = r->right;
        else return r;
    }
    return NULL;
}
void kNhoNhat(Node *r, int &k, int &kq) {       // LNR, giảm k dần
    if (!r || k == 0) return;
    kNhoNhat(r->left, k, kq);
    if (--k == 0) { kq = r->data; return; }
    kNhoNhat(r->right, k, kq);
}
int main() {
    Node *r = NULL;
    for (int x : {50, 30, 70, 20, 40, 60, 80}) r = them(r, x);
    int k = 3, kq = -1; kNhoNhat(r, k, kq);
    cout << laBST(r, LLONG_MIN, LLONG_MAX) << " " << LCA(r, 20, 40)->data << " " << kq << endl;  // 1 30 40
    return 0;
}
```

## 5.4 Cây AVL (BST tự cân bằng)

**Điều kiện**: với mọi nút, `|cao(trái) - cao(phải)| ≤ 1`. Thêm/xoá/tìm luôn O(log n).

**Bốn trường hợp mất cân bằng** (hệ số cân bằng `bf = cao(trái) - cao(phải)`):

| Trường hợp | Điều kiện | Cách xử lý |
|---|---|---|
| LL | bf > 1 và bf(con trái) ≥ 0 | quay phải tại nút |
| RR | bf < -1 và bf(con phải) ≤ 0 | quay trái tại nút |
| LR | bf > 1 và bf(con trái) < 0 | quay trái con trái, rồi quay phải |
| RL | bf < -1 và bf(con phải) > 0 | quay phải con phải, rồi quay trái |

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
void NLR(Node *r) { if (r) { cout << r->data << " "; NLR(r->left); NLR(r->right); } }

int main() {
    Node *r = NULL;
    for (int x : {10, 20, 30, 40, 50, 25}) r = them(r, x);
    NLR(r); cout << endl;                       // 30 20 10 25 40 50
    r = xoa(r, 10);
    NLR(r); cout << endl;                       // 30 20 25 40 50
    return 0;
}
```

---
# CHƯƠNG 6. ĐỒ THỊ

## 6.1 Biểu diễn đồ thị

| Cách biểu diễn | Bộ nhớ | Kiểm tra cạnh (u,v) | Duyệt kề của u | Khi nào dùng |
|---|---|---|---|---|
| Ma trận kề | O(V²) | O(1) | O(V) | đồ thị dày, V ≤ ~2000, Floyd |
| Danh sách cạnh | O(E) | O(E) | O(E) | Kruskal, Bellman-Ford |
| Danh sách kề | O(V + E) | O(deg) | O(deg) | **mặc định** cho DFS/BFS/Dijkstra/Prim |

### Dạng 1: Đọc đồ thị và chuyển qua lại giữa ba cách biểu diễn

```cpp
#include <iostream>
#include <vector>
using namespace std;

int n = 5, m = 5;
int a[10][10];
vector<int> ke[10];
struct Canh { int u, v, w; };
vector<Canh> dsCanh;

int main() {
    int e[][3] = {{1,2,4},{1,3,1},{2,4,2},{3,4,5},{4,5,3}};
    for (auto &c : e) {
        a[c[0]][c[1]] = a[c[1]][c[0]] = c[2];       // ma trận kề (vô hướng, có trọng số)
        ke[c[0]].push_back(c[1]);                   // danh sách kề
        ke[c[1]].push_back(c[0]);
        dsCanh.push_back({c[0], c[1], c[2]});       // danh sách cạnh
    }
    for (int u = 1; u <= n; u++) {
        cout << u << ": ";
        for (int v : ke[u]) cout << v << " ";
        cout << endl;
    }
    return 0;
}
```

## 6.2 Duyệt đồ thị: DFS và BFS

- **DFS** (ngăn xếp/đệ quy): O(V + E). Dùng cho: thành phần liên thông, chu trình, sắp xếp topo, cầu/khớp, đường đi bất kỳ.
- **BFS** (hàng đợi): O(V + E). Dùng cho: **đường đi ngắn nhất trên đồ thị không trọng số / trọng số đều**, tầng, mê cung.

### Dạng 1: DFS và BFS cơ bản (có truy vết đường đi)

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int n = 7;
vector<int> ke[10];
bool daTham[10];
int cha[10];

void dfs(int u) {
    daTham[u] = true;
    cout << u << " ";
    for (int v : ke[u]) if (!daTham[v]) { cha[v] = u; dfs(v); }
}
void bfs(int s) {
    fill(daTham, daTham + 10, false);
    queue<int> q; q.push(s); daTham[s] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << u << " ";
        for (int v : ke[u]) if (!daTham[v]) { daTham[v] = true; cha[v] = u; q.push(v); }
    }
}
void duongDi(int s, int t) {                    // sau khi đã BFS/DFS từ s
    if (!daTham[t]) { cout << "Khong co duong di"; return; }
    vector<int> p;
    for (int v = t; v != s; v = cha[v]) p.push_back(v);
    p.push_back(s);
    reverse(p.begin(), p.end());
    for (int v : p) cout << v << " ";
}
int main() {
    int e[][2] = {{1,2},{1,3},{2,4},{2,5},{3,6},{3,7}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); ke[c[1]].push_back(c[0]); }
    dfs(1); cout << endl;       // 1 2 4 5 3 6 7
    bfs(1); cout << endl;       // 1 2 3 4 5 6 7
    duongDi(1, 7); cout << endl;// 1 3 7
    return 0;
}
```

### Dạng 2: Đếm thành phần liên thông

```cpp
#include <iostream>
#include <vector>
using namespace std;

int n = 6;
vector<int> ke[10];
bool daTham[10];
void dfs(int u) { daTham[u] = true; for (int v : ke[u]) if (!daTham[v]) dfs(v); }

int main() {
    int e[][2] = {{1,2},{2,3},{4,5}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); ke[c[1]].push_back(c[0]); }
    int dem = 0;
    for (int u = 1; u <= n; u++) if (!daTham[u]) { dem++; dfs(u); }
    cout << dem << endl;                         // 3 ({1,2,3}, {4,5}, {6})
    return 0;
}
```

### Dạng 3: BFS trên lưới / mê cung (đường đi ngắn nhất)

```cpp
#include <iostream>
#include <queue>
#include <cstring>
using namespace std;

int main() {
    char g[5][6] = {"S.#..", "..#.#", "....#", ".##..", "...E."};
    int n = 5, m = 5, d[5][5];
    memset(d, -1, sizeof(d));
    int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
    queue<pair<int,int>> q;
    q.push({0, 0}); d[0][0] = 0;
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx >= 0 && nx < n && ny >= 0 && ny < m && g[nx][ny] != '#' && d[nx][ny] == -1) {
                d[nx][ny] = d[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }
    cout << d[4][3] << endl;                    // 7
    return 0;
}
```

### Dạng 4: Phát hiện chu trình

```cpp
#include <iostream>
#include <vector>
using namespace std;

int n = 4;
vector<int> ke[10];
int mau[10];            // 0: chưa thăm, 1: đang thăm, 2: xong
bool visited[10];

// Đồ thị VÔ hướng: gặp đỉnh đã thăm không phải cha → có chu trình
bool chuTrinhVoHuong(int u, int cha) {
    visited[u] = true;
    for (int v : ke[u]) {
        if (!visited[v]) { if (chuTrinhVoHuong(v, u)) return true; }
        else if (v != cha) return true;
    }
    return false;
}
// Đồ thị CÓ hướng: gặp đỉnh "đang thăm" (cạnh ngược) → có chu trình
vector<int> kh[10];
bool chuTrinhCoHuong(int u) {
    mau[u] = 1;
    for (int v : kh[u]) {
        if (mau[v] == 1) return true;
        if (mau[v] == 0 && chuTrinhCoHuong(v)) return true;
    }
    mau[u] = 2;
    return false;
}
int main() {
    int e[][2] = {{1,2},{2,3},{3,1},{3,4}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); ke[c[1]].push_back(c[0]); kh[c[0]].push_back(c[1]); }
    cout << chuTrinhVoHuong(1, 0) << " " << chuTrinhCoHuong(1) << endl;     // 1 1
    return 0;
}
```

### Dạng 5: Kiểm tra đồ thị hai phía (tô hai màu bằng BFS)

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int n = 4;
vector<int> ke[10];
int mau[10];            // 0: chưa tô; 1, 2: hai màu

bool haiPhia(int s) {
    queue<int> q; q.push(s); mau[s] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : ke[u]) {
            if (!mau[v]) { mau[v] = 3 - mau[u]; q.push(v); }
            else if (mau[v] == mau[u]) return false;
        }
    }
    return true;
}
int main() {
    int e[][2] = {{1,2},{2,3},{3,4},{4,1}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); ke[c[1]].push_back(c[0]); }
    cout << haiPhia(1) << endl;                  // 1 (chu trình chẵn)
    return 0;
}
```

### Dạng 6: Sắp xếp topo (đồ thị có hướng không chu trình)

**Kahn (BFS, theo bậc vào)**:

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int n = 6, vao[10];
vector<int> ke[10];

int main() {
    int e[][2] = {{5,2},{5,0},{4,0},{4,1},{2,3},{3,1}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); vao[c[1]]++; }
    queue<int> q;
    for (int u = 0; u < n; u++) if (!vao[u]) q.push(u);
    vector<int> kq;
    while (!q.empty()) {
        int u = q.front(); q.pop(); kq.push_back(u);
        for (int v : ke[u]) if (--vao[v] == 0) q.push(v);
    }
    if ((int)kq.size() < n) cout << "Co chu trinh";
    else for (int x : kq) cout << x << " ";      // 4 5 2 0 3 1
    return 0;
}
```

## 6.3 Đồ thị Euler

**Điều kiện** (đồ thị liên thông):

| | Chu trình Euler | Đường đi Euler |
|---|---|---|
| Vô hướng | mọi đỉnh bậc chẵn | đúng 0 hoặc 2 đỉnh bậc lẻ (nếu 2: bắt đầu từ một đỉnh bậc lẻ) |
| Có hướng | `vào(u) = ra(u)` ∀u | tồn tại đỉnh `ra - vào = 1` (đầu), đỉnh `vào - ra = 1` (cuối), còn lại cân bằng |

**Thuật toán Hierholzer** (dùng stack): O(V + E).

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

int n = 5, a[10][10];

int main() {
    int e[][2] = {{1,2},{2,3},{3,1},{1,4},{4,5},{5,1}};
    for (auto &c : e) a[c[0]][c[1]] = a[c[1]][c[0]] = 1;
    for (int u = 1; u <= n; u++) {                // kiểm tra bậc chẵn
        int deg = 0; for (int v = 1; v <= n; v++) deg += a[u][v];
        if (deg % 2) { cout << "Khong co chu trinh Euler"; return 0; }
    }
    stack<int> st; vector<int> ce;
    st.push(1);
    while (!st.empty()) {
        int u = st.top(), v;
        for (v = 1; v <= n; v++) if (a[u][v]) break;
        if (v <= n) { a[u][v] = a[v][u] = 0; st.push(v); }      // xoá cạnh, đi tiếp
        else { ce.push_back(u); st.pop(); }                      // hết cạnh → đưa vào kết quả
    }
    reverse(ce.begin(), ce.end());
    for (int x : ce) cout << x << " ";
    cout << endl;
    return 0;
}
```

## 6.4 Cây khung và cây khung nhỏ nhất (MST)

### Dạng 1: Cây khung bằng DFS/BFS (lấy các cạnh dẫn tới đỉnh mới)

Đã có sẵn trong mảng `cha[]` ở phần DFS/BFS: các cạnh `(cha[v], v)` tạo thành cây khung.

### Dạng 2: Kruskal (sắp cạnh + DSU) – O(E log E)

**Dùng khi**: đồ thị thưa, đã có danh sách cạnh.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Canh { int u, v, w; };
int cha[100];

int tim(int x) { return cha[x] == x ? x : cha[x] = tim(cha[x]); }   // nén đường đi
bool hop(int a, int b) {
    a = tim(a); b = tim(b);
    if (a == b) return false;
    cha[b] = a; return true;
}
int main() {
    int n = 5;
    vector<Canh> e = {{1,2,1},{1,3,4},{2,3,2},{2,4,5},{3,4,3},{4,5,7},{3,5,6}};
    for (int i = 1; i <= n; i++) cha[i] = i;
    sort(e.begin(), e.end(), [](Canh a, Canh b) { return a.w < b.w; });
    int tong = 0;
    for (auto &c : e)
        if (hop(c.u, c.v)) { tong += c.w; cout << c.u << "-" << c.v << " "; }
    cout << "\nTong: " << tong << endl;          // 1-2 2-3 3-4 3-5 ; Tong: 12
    return 0;
}
```

### Dạng 3: Prim (hàng đợi ưu tiên) – O(E log V)

**Dùng khi**: đồ thị dày, có danh sách kề.

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int,int> pii;                      // (trọng số, đỉnh)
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
    cout << tong << endl;                        // 12
    return 0;
}
```

## 6.5 Đường đi ngắn nhất

| Thuật toán | Bài toán | Độ phức tạp | Trọng số âm |
|---|---|---|---|
| BFS | 1 nguồn, không trọng số | O(V + E) | — |
| Dijkstra | 1 nguồn, trọng số ≥ 0 | O((V + E) log V) | **Không** |
| Bellman-Ford | 1 nguồn, phát hiện chu trình âm | O(V·E) | Có |
| Floyd-Warshall | mọi cặp đỉnh | O(V³) | Có (không chu trình âm) |

### Dạng 1: Dijkstra (priority_queue, có truy vết)

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

typedef pair<int,int> pii;
const int INF = 1e9;
vector<pii> ke[100];
int d[100], cha[100];

int main() {
    int n = 5;
    int e[][3] = {{1,2,10},{1,3,3},{3,2,4},{2,4,2},{3,4,8},{4,5,5}};
    for (auto &c : e) { ke[c[0]].push_back({c[1], c[2]}); ke[c[1]].push_back({c[0], c[2]}); }

    fill(d, d + n + 1, INF);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    d[1] = 0; pq.push({0, 1});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du > d[u]) continue;                  // bản ghi cũ
        for (auto [v, w] : ke[u])
            if (d[u] + w < d[v]) { d[v] = d[u] + w; cha[v] = u; pq.push({d[v], v}); }
    }
    for (int u = 1; u <= n; u++) cout << d[u] << " ";       // 0 7 3 9 14
    cout << endl;
    vector<int> p;
    for (int v = 5; v != 1; v = cha[v]) p.push_back(v);
    p.push_back(1); reverse(p.begin(), p.end());
    for (int v : p) cout << v << " ";                       // 1 3 2 4 5
    return 0;
}
```

### Dạng 2: Bellman-Ford (trọng số âm, phát hiện chu trình âm)

Lặp V-1 lần nới lỏng mọi cạnh; nếu lần thứ V vẫn nới lỏng được → có chu trình âm.

```cpp
#include <iostream>
#include <vector>
using namespace std;

struct Canh { int u, v, w; };

int main() {
    int n = 5;
    vector<Canh> e = {{1,2,6},{1,3,7},{2,3,8},{2,4,5},{2,5,-4},{3,4,-3},{3,5,9},{4,2,-2},{5,4,7},{5,1,2}};
    const int INF = 1e9;
    vector<int> d(n + 1, INF);
    d[1] = 0;
    for (int i = 1; i < n; i++)
        for (auto &c : e)
            if (d[c.u] != INF && d[c.u] + c.w < d[c.v]) d[c.v] = d[c.u] + c.w;
    bool am = false;
    for (auto &c : e) if (d[c.u] != INF && d[c.u] + c.w < d[c.v]) am = true;
    if (am) cout << "Co chu trinh am";
    else for (int u = 1; u <= n; u++) cout << d[u] << " ";  // 0 2 7 4 -2
    return 0;
}
```

### Dạng 3: Floyd–Warshall (mọi cặp)

> Thứ tự vòng lặp: **k ngoài cùng**. Đặt k ở trong sẽ sai.

```cpp
#include <iostream>
using namespace std;

const int INF = 1e9;
int n = 4, d[10][10];

int main() {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) d[i][j] = (i == j) ? 0 : INF;
    int e[][3] = {{1,2,5},{2,3,3},{3,4,1},{1,4,10}};
    for (auto &c : e) d[c[0]][c[1]] = d[c[1]][c[0]] = c[2];
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j])
                    d[i][j] = d[i][k] + d[k][j];
    cout << d[1][4] << endl;                     // 9
    return 0;
}
```

---

# CHƯƠNG 7. BẢNG NHẬN DẠNG ĐỀ BÀI

| Dấu hiệu trong đề | Thuật toán / cấu trúc | Mục |
|---|---|---|
| "Liệt kê tất cả…" theo thứ tự từ điển, n nhỏ (≤ 20) | Sinh hoặc quay lui | 2.1, 2.3 |
| "Liệt kê/đếm cấu hình thoả điều kiện" (N hậu, tô màu, tập con tổng S) | Quay lui + cắt tỉa | 2.3 |
| "Chọn nhiều nhất / ít nhất…", có thể sắp xếp rồi chọn | Tham lam | 2.4 |
| "Tối ưu" + có phản ví dụ cho tham lam, n·W ≲ 10⁷ | Quy hoạch động | 2.7 |
| "Đếm số cách" + có truy hồi | Quy hoạch động | 2.7 |
| Tối ưu tổ hợp, không có QHĐ khả thi (n ≤ 20–30) | Nhánh cận / bitmask DP | 2.6 |
| Bài lớn chia đôi độc lập, gộp được | Chia để trị / Merge sort | 2.5 |
| "Đếm cặp thoả mãn…" trên mảng | Merge sort / nhị phân / hai con trỏ | 2.5, 3 |
| Mảng đã sắp + tìm giá trị | Tìm kiếm nhị phân | 3.4 |
| "Giá trị nhỏ nhất thoả điều kiện đơn điệu" | Chặt nhị phân trên đáp số | 3.4 |
| Ngoặc, biểu thức, "đóng/mở", hoàn tác | Stack | 4.3 |
| "Phần tử lớn hơn/nhỏ hơn gần nhất", histogram | Stack đơn điệu | 4.3 |
| Cửa sổ trượt max/min | Deque đơn điệu | 4.4 |
| Phục vụ lần lượt, BFS, mô phỏng vòng | Queue | 4.4 |
| "Phần tử lớn nhất/nhỏ nhất liên tục", Dijkstra, Huffman | Priority queue (heap) | 4.4, 6.5 |
| Chèn/xoá giữa danh sách nhiều lần, không cần truy cập ngẫu nhiên | Danh sách liên kết | 4.1–4.2 |
| Tập có thứ tự, tìm/chèn/xoá O(log n) | BST cân bằng / `set`, `map` | 5.3–5.4 |
| Quan hệ cha–con, phân cấp, biểu thức | Cây | 5 |
| Đường đi ngắn nhất, đồ thị không trọng số / lưới | BFS | 6.2 |
| Đường đi ngắn nhất, trọng số ≥ 0 | Dijkstra | 6.5 |
| Có trọng số âm / phát hiện chu trình âm | Bellman-Ford | 6.5 |
| Mọi cặp đỉnh, V ≤ 400 | Floyd–Warshall | 6.5 |
| Nối tất cả với chi phí nhỏ nhất | Kruskal / Prim | 6.4 |
| Thứ tự thực hiện có ràng buộc "A trước B" | Sắp xếp topo | 6.2 |
| Đi qua mọi cạnh đúng một lần | Euler | 6.3 |
| Chia thành hai nhóm không xung đột | Đồ thị hai phía | 6.2 |
| Nhóm các phần tử "cùng loại", gộp tập hợp | DSU (Union-Find) | 6.4 |

**Chọn thuật toán theo giới hạn n** (1 giây, C++):

| n | Có thể dùng |
|---|---|
| ≤ 10–11 | O(n!), hoán vị |
| ≤ 20–25 | O(2ⁿ), quay lui, bitmask |
| ≤ 400–500 | O(n³) |
| ≤ 5·10³ | O(n²) |
| ≤ 10⁶ | O(n log n) |
| ≤ 10⁷–10⁸ | O(n) |
| ≤ 10¹⁸ | O(log n) |

---

# CHƯƠNG 8. LỖI SINH VIÊN HAY MẮC

**Chung**
1. Quên khởi tạo/reset mảng toàn cục giữa các test (`daTham`, `d[]`, bộ đếm `dem`).
2. Lệch chỉ số 0-based / 1-based (đọc từ 1 nhưng duyệt từ 0, hoặc ngược lại).
3. Mảng quá nhỏ → tràn bộ nhớ (cần `MAX = n + vài phần tử`, ma trận kề `[n+1][n+1]`).
4. Nhầm `=` và `==` trong điều kiện `if`.
5. Tràn số `int` khi nhân/cộng lớn (dùng `long long`), và tràn khi `l + r` (dùng `l + (r - l) / 2`).
6. Dùng `abs()` cho `long long` mà gọi bản `int`.
7. Dùng `INF` quá lớn rồi cộng hai `INF` gây tràn (Floyd, Bellman-Ford phải kiểm tra `< INF` trước).

**Thuật toán sinh / quay lui**
8. Sai điều kiện dừng ở `sinh()` (so sánh `i == 0` thay vì kiểm tra hết cấu hình).
9. Quên **hoàn trạng thái** sau khi gọi đệ quy (`daDung[v] = false`).
10. Đặt `cnt++` sai chỗ (ở mọi lời gọi thay vì chỉ ở cấu hình hoàn chỉnh).

**Đệ quy / chia để trị**
11. Thiếu điều kiện dừng → tràn stack.
12. Lũy thừa nhanh gọi hai lần `power(x, n/2)` → vẫn O(n).
13. Fibonacci đệ quy không nhớ → O(2ⁿ).

**Tham lam**
14. Dùng tham lam khi chưa có chứng minh (đổi tiền {1,3,4}, cái túi 0/1 theo đơn giá).
15. Sắp xếp sai tiêu chí (hoạt động phải sắp theo thời gian *kết thúc*, không phải bắt đầu).

**Quy hoạch động**
16. Quên cơ sở (`F[0][0] = 1`, hay `F[0][w] = 0`).
17. Cái túi 1 chiều: duyệt `w` **tăng** dần (thành cái túi không giới hạn) thay vì giảm dần.
18. Đếm số cách đổi tiền: đổi thứ tự hai vòng lặp → đếm hoán vị thay vì tổ hợp.

**Sắp xếp / tìm kiếm**
19. Comparator dùng `<=` hoặc không thoả strict weak ordering → `sort` có thể crash.
20. Chốt quick sort là phần tử đầu với mảng đã sắp → O(n²).
21. Nhị phân sai biên (`l < r` vs `l <= r`, `m = (l + r) / 2` vs `m + 1`) → lặp vô hạn.
22. Nhị phân trên mảng **chưa sắp xếp**.

**DSLK / Stack / Queue / Cây**
23. Cấp phát node nhưng quên `next = NULL` → con trỏ rác.
24. Truyền `Node *head` (theo giá trị) thay vì `Node *&head` khi hàm cần thay đổi đầu danh sách.
25. Xoá nút nhưng không cập nhật `prev`/`next`/`tail`.
26. `pop()`/`top()` trên stack, queue rỗng.
27. Hàng đợi vòng: không phân biệt được đầy/rỗng khi dùng hai chỉ số `front`/`rear` (cần biến `sz`).
28. BST: xoá nút hai con mà quên gán lại `r->right = xoa(r->right, k->data)`.
29. AVL: quên cập nhật chiều cao sau khi quay; nhầm bốn trường hợp LL/LR/RR/RL.

**Đồ thị**
30. DFS/BFS quên đánh dấu `daTham` khi *đẩy vào queue* (không phải khi lấy ra) → một đỉnh vào queue nhiều lần.
31. Dijkstra với trọng số âm → sai kết quả (phải dùng Bellman-Ford).
32. Floyd: đặt vòng `k` ở trong cùng.
33. Đồ thị vô hướng: quên thêm cạnh theo cả hai chiều.
34. Phát hiện chu trình vô hướng: quên loại trừ đỉnh cha → báo nhầm có chu trình.
35. Kruskal: quên nén đường đi ở DSU → chậm.

---

## Tài liệu tham khảo

- Nguyễn Duy Phương, Nguyễn Mạnh Sơn. *Bài giảng Cấu trúc dữ liệu và giải thuật*. Học viện Công nghệ Bưu chính Viễn thông, 2020.
- Cormen, Leiserson, Rivest, Stein. *Introduction to Algorithms*.
- Sedgewick, Wayne. *Algorithms*.
