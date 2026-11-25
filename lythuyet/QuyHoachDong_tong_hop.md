# TỔNG HỢP CÁC DẠNG BÀI QUY HOẠCH ĐỘNG (DYNAMIC PROGRAMMING) – C++

> Mỗi dạng gồm: **nhận dạng → định nghĩa trạng thái → công thức truy hồi → cơ sở → độ phức tạp → code mẫu C++ hoàn chỉnh**.
> Code viết theo phong cách C-style, mỗi đoạn là một chương trình độc lập, đã biên dịch thử với `g++ -std=c++17`.

## Mục lục

1. [Khung tổng quát](#1-khung-tổng-quát)
2. [Nhóm 1 – QHĐ một chiều cơ bản](#2-nhóm-1--qhđ-một-chiều-cơ-bản)
3. [Nhóm 2 – Dãy con và xâu](#3-nhóm-2--dãy-con-và-xâu)
4. [Nhóm 3 – Cái túi và các biến thể](#4-nhóm-3--cái-túi-và-các-biến-thể)
5. [Nhóm 4 – QHĐ trên lưới](#5-nhóm-4--qhđ-trên-lưới)
6. [Nhóm 5 – QHĐ trên đoạn (Interval DP)](#6-nhóm-5--qhđ-trên-đoạn-interval-dp)
7. [Nhóm 6 – QHĐ bitmask](#7-nhóm-6--qhđ-bitmask)
8. [Nhóm 7 – QHĐ chữ số (Digit DP)](#8-nhóm-7--qhđ-chữ-số-digit-dp)
9. [Nhóm 8 – QHĐ trên cây và DAG](#9-nhóm-8--qhđ-trên-cây-và-dag)
10. [Nhóm 9 – QHĐ trạng thái (state machine) và đếm tổ hợp](#10-nhóm-9--qhđ-máy-trạng-thái-và-đếm-tổ-hợp)
11. [Bảng nhận dạng đề bài](#11-bảng-nhận-dạng-đề-bài)
12. [Lỗi sinh viên hay mắc](#12-lỗi-sinh-viên-hay-mắc)

---

# 1. KHUNG TỔNG QUÁT

## 1.1 Khi nào dùng QHĐ?

Bài toán cần có **cả hai** tính chất:

1. **Bài toán con gối nhau (overlapping subproblems)**: cùng một bài toán con bị gọi lại nhiều lần (đệ quy thuần tuý sẽ O(2ⁿ)).
2. **Cấu trúc con tối ưu (optimal substructure)**: nghiệm tối ưu của bài lớn được xây từ nghiệm tối ưu của bài con.

Ngoài ra cần **đủ bộ nhớ** để lưu bảng phương án (số trạng thái không quá ~10⁷).

## 1.2 Quy trình 5 bước

| Bước | Nội dung | Câu hỏi tự hỏi |
|---|---|---|
| 1 | **Trạng thái** `F[...]` | "Cần biết những gì để quyết định bước tiếp theo?" |
| 2 | **Công thức truy hồi** | "`F[...]` được suy ra từ những trạng thái nhỏ hơn nào?" |
| 3 | **Cơ sở** | "Trạng thái nhỏ nhất bằng bao nhiêu?" |
| 4 | **Thứ tự tính** | "Duyệt thế nào để mọi trạng thái cần dùng đã tính xong?" |
| 5 | **Đáp án và truy vết** | "Đáp án là `F[?]`; để in nghiệm thì lưu lựa chọn hoặc lần ngược" |

**Độ phức tạp** = (số trạng thái) × (chi phí chuyển mỗi trạng thái).

## 1.3 Hai cách cài đặt

| | Top-down (đệ quy + memo) | Bottom-up (bảng) |
|---|---|---|
| Ưu | dễ viết từ công thức; chỉ tính trạng thái cần | nhanh, không tràn stack, tối ưu bộ nhớ dễ |
| Nhược | tốn stack, chậm hơn một chút | phải xác định đúng thứ tự duyệt |

**Mẫu top-down:**

```cpp
#include <iostream>
#include <cstring>
using namespace std;

long long memo[100];
long long F(int n) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    return memo[n] = F(n - 1) + F(n - 2);
}
int main() {
    memset(memo, -1, sizeof(memo));
    cout << F(50) << endl;                      // 12586269025
    return 0;
}
```

**Mẫu bottom-up (tối ưu bộ nhớ chỉ giữ 2 giá trị):**

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 50;
    long long a = 0, b = 1;
    for (int i = 2; i <= n; i++) { long long c = a + b; a = b; b = c; }
    cout << b << endl;                          // 12586269025
    return 0;
}
```

## 1.4 Các kỹ thuật chung

- **Truy vết**: lưu thêm mảng `trace[]` (lựa chọn đã dùng) hoặc so sánh `F[i]` với các ứng viên để lần ngược.
- **Mảng lăn (rolling array)**: nếu `F[i]` chỉ phụ thuộc hàng `i-1` → dùng 2 hàng hoặc 1 hàng (chú ý chiều duyệt).
- **Modulo**: với bài đếm, luôn `% MOD` sau mỗi phép cộng/nhân; dùng `long long`.
- **Chiều duyệt trong cái túi 1 chiều**: 0/1 → duyệt `w` **giảm dần**; không giới hạn → duyệt **tăng dần**.

---

# 2. NHÓM 1 – QHĐ MỘT CHIỀU CƠ BẢN

## Dạng 1.1: Leo cầu thang / lát gạch (đếm cách – kiểu Fibonacci)

`F[i] = F[i-1] + F[i-2]` (bước 1 hoặc 2 bậc). Mở rộng: bước `1..k` → `F[i] = Σ F[i-j]`; có bậc cấm → `F[i] = 0` tại bậc đó.

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 5;
    long long F[100] = {};
    F[0] = 1;                                   // 1 cách "đứng yên" ở bậc 0
    for (int i = 1; i <= n; i++) {
        F[i] = F[i - 1];
        if (i >= 2) F[i] += F[i - 2];
    }
    cout << F[n] << endl;                       // 8
    return 0;
}
```

**Các bài cùng khuôn**: lát hình chữ nhật 2×n bằng domino (`F[n] = F[n-1] + F[n-2]`); đếm xâu nhị phân độ dài n không có hai số 1 liên tiếp (= `Fib(n+2)`, n = 5 → 13).

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 5;
    long long ket0 = 1, ket1 = 1;               // số xâu độ dài 1 kết thúc bằng 0 / bằng 1
    for (int i = 2; i <= n; i++) {
        long long moi0 = ket0 + ket1;           // thêm 0 vào sau bất kỳ xâu nào
        long long moi1 = ket0;                  // thêm 1 chỉ sau xâu kết thúc bằng 0
        ket0 = moi0; ket1 = moi1;
    }
    cout << ket0 + ket1 << endl;                // 13
    return 0;
}
```

## Dạng 1.2: Chọn không kề nhau, tổng lớn nhất (House Robber)

`F[i] = max(F[i-1], F[i-2] + a[i])`.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a[] = {0, 2, 7, 9, 3, 1}, n = 5;
    int F[100] = {};
    F[1] = a[1];
    for (int i = 2; i <= n; i++) F[i] = max(F[i - 1], F[i - 2] + a[i]);
    cout << F[n] << endl;                       // 12
    return 0;
}
```

## Dạng 1.3: Dãy con liên tiếp có tổng lớn nhất (Kadane)

`F[i]` = tổng lớn nhất của đoạn **kết thúc tại i** = `max(a[i], F[i-1] + a[i])`. Đáp án = `max F[i]`.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a[] = {-2, 1, -3, 4, -1, 2, 1, -5, 4}, n = 9;
    int cur = a[0], best = a[0];
    for (int i = 1; i < n; i++) { cur = max(a[i], cur + a[i]); best = max(best, cur); }
    cout << best << endl;                       // 6
    return 0;
}
```

## Dạng 1.4: Tích lớn nhất của đoạn liên tiếp (giữ cả max và min)

Số âm làm đảo chiều, nên giữ cả `max` và `min` tại mỗi vị trí.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a[] = {2, 3, -2, 4, -1}, n = 5;
    int mx = a[0], mn = a[0], best = a[0];
    for (int i = 1; i < n; i++) {
        int x = mx * a[i], y = mn * a[i];
        mx = max({a[i], x, y});
        mn = min({a[i], x, y});
        best = max(best, mx);
    }
    cout << best << endl;                       // 48
    return 0;
}
```

---

# 3. NHÓM 2 – DÃY CON VÀ XÂU

## Dạng 2.1: Dãy con tăng dài nhất (LIS)

`L[i]` = độ dài LIS **kết thúc tại i** = `1 + max L[j]` với `j < i, a[j] < a[i]`. O(n²). Bản `lower_bound` O(n log n) chỉ cho độ dài.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int a[] = {10, 9, 2, 5, 3, 7, 101, 18}, n = 8;

    // O(n^2) + truy vết
    int L[100], tr[100], kq = 0, cuoi = 0;
    for (int i = 0; i < n; i++) {
        L[i] = 1; tr[i] = -1;
        for (int j = 0; j < i; j++)
            if (a[j] < a[i] && L[j] + 1 > L[i]) { L[i] = L[j] + 1; tr[i] = j; }
        if (L[i] > kq) { kq = L[i]; cuoi = i; }
    }
    cout << kq << ": ";
    vector<int> s;
    for (int i = cuoi; i != -1; i = tr[i]) s.push_back(a[i]);
    reverse(s.begin(), s.end());
    for (int x : s) cout << x << " ";
    cout << endl;                                // 4: 2 5 7 101

    // O(n log n): tails[k] = giá trị cuối nhỏ nhất của dãy tăng độ dài k+1
    vector<int> t;
    for (int i = 0; i < n; i++) {
        auto it = lower_bound(t.begin(), t.end(), a[i]);        // dãy tăng NGẶT
        if (it == t.end()) t.push_back(a[i]); else *it = a[i];
    }
    cout << t.size() << endl;                    // 4
    return 0;
}
```
> Dãy **không giảm** (cho phép bằng nhau): dùng `upper_bound` thay `lower_bound`.

## Dạng 2.2: Đếm số dãy con tăng dài nhất

Thêm `cnt[i]` = số LIS kết thúc tại i.

```cpp
#include <iostream>
using namespace std;

int main() {
    int a[] = {1, 3, 5, 4, 7}, n = 5, L[10], cnt[10], best = 0, kq = 0;
    for (int i = 0; i < n; i++) {
        L[i] = cnt[i] = 1;
        for (int j = 0; j < i; j++) if (a[j] < a[i]) {
            if (L[j] + 1 > L[i]) { L[i] = L[j] + 1; cnt[i] = cnt[j]; }
            else if (L[j] + 1 == L[i]) cnt[i] += cnt[j];
        }
        best = max(best, L[i]);
    }
    for (int i = 0; i < n; i++) if (L[i] == best) kq += cnt[i];
    cout << best << " " << kq << endl;           // 4 2
    return 0;
}
```

## Dạng 2.3: Dãy con tăng có tổng lớn nhất và dãy con bitonic

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    // (a) Tổng lớn nhất của dãy con tăng
    int a[] = {1, 101, 2, 3, 100, 4, 5}, n = 7, S[20], best = 0;
    for (int i = 0; i < n; i++) {
        S[i] = a[i];
        for (int j = 0; j < i; j++) if (a[j] < a[i]) S[i] = max(S[i], S[j] + a[i]);
        best = max(best, S[i]);
    }
    cout << best << endl;                        // 106

    // (b) Dãy con bitonic (tăng rồi giảm) dài nhất = max(lis[i] + lds[i] - 1)
    int b[] = {1, 11, 2, 10, 4, 5, 2, 1}, m = 8, lis[20], lds[20], kq = 0;
    for (int i = 0; i < m; i++) {
        lis[i] = 1;
        for (int j = 0; j < i; j++) if (b[j] < b[i]) lis[i] = max(lis[i], lis[j] + 1);
    }
    for (int i = m - 1; i >= 0; i--) {
        lds[i] = 1;
        for (int j = m - 1; j > i; j--) if (b[j] < b[i]) lds[i] = max(lds[i], lds[j] + 1);
    }
    for (int i = 0; i < m; i++) kq = max(kq, lis[i] + lds[i] - 1);
    cout << kq << endl;                          // 6
    return 0;
}
```

## Dạng 2.4: Dãy con chung dài nhất (LCS) – có truy vết

`F[i][j] = F[i-1][j-1] + 1` nếu `a[i] == b[j]`, ngược lại `max(F[i-1][j], F[i][j-1])`. O(n·m).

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
            F[i][j] = (a[i-1] == b[j-1]) ? F[i-1][j-1] + 1 : max(F[i-1][j], F[i][j-1]);
    cout << F[n][m] << endl;                     // 4

    string s;
    for (int i = n, j = m; i > 0 && j > 0;) {
        if (a[i-1] == b[j-1]) { s = a[i-1] + s; i--; j--; }
        else if (F[i-1][j] >= F[i][j-1]) i--;
        else j--;
    }
    cout << s << endl;                           // BCBA
    return 0;
}
```

## Dạng 2.5: Xâu con chung dài nhất (Longest Common Substring – liên tiếp)

Khác LCS ở chỗ **khi khác nhau thì `F = 0`**; đáp án là `max` của cả bảng.

```cpp
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int F[100][100];
int main() {
    string a = "abcdxyz", b = "xyzabcd";
    int n = a.size(), m = b.size(), best = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            F[i][j] = (a[i-1] == b[j-1]) ? F[i-1][j-1] + 1 : 0;
            best = max(best, F[i][j]);
        }
    cout << best << endl;                        // 4 ("abcd")
    return 0;
}
```

## Dạng 2.6: Khoảng cách chỉnh sửa (Edit Distance)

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
            F[i][j] = min({F[i-1][j] + 1, F[i][j-1] + 1, F[i-1][j-1] + (a[i-1] != b[j-1])});
    cout << F[n][m] << endl;                     // 3
    return 0;
}
```

## Dạng 2.7: Dãy con / xâu con đối xứng (Palindrome)

- **Dãy con đối xứng dài nhất (LPS)**: `F[i][j] = F[i+1][j-1] + 2` nếu `s[i]==s[j]`, ngược lại `max(F[i+1][j], F[i][j-1])`. (Cũng bằng LCS của `s` và `reverse(s)`.)
- **Xâu con đối xứng dài nhất**: bảng boolean `pal[i][j]`.

```cpp
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int F[100][100];
bool pal[100][100];
int main() {
    // (a) Dãy con đối xứng dài nhất
    string s = "bbbab"; int n = s.size();
    for (int i = n - 1; i >= 0; i--) {
        F[i][i] = 1;
        for (int j = i + 1; j < n; j++)
            F[i][j] = (s[i] == s[j]) ? F[i+1][j-1] + 2 : max(F[i+1][j], F[i][j-1]);
    }
    cout << F[0][n - 1] << endl;                 // 4

    // (b) Xâu con đối xứng dài nhất (liên tiếp)
    string t = "babad"; int m = t.size(), bd = 0, len = 1;
    for (int i = m - 1; i >= 0; i--)
        for (int j = i; j < m; j++) {
            pal[i][j] = (t[i] == t[j]) && (j - i < 3 || pal[i+1][j-1]);
            if (pal[i][j] && j - i + 1 > len) { len = j - i + 1; bd = i; }
        }
    cout << t.substr(bd, len) << endl;           // bab (hoặc aba – cùng độ dài 3, tuỳ cách duyệt)
    return 0;
}
```

## Dạng 2.8: Tách xâu (Word Break) và giải mã (Decode Ways)

```cpp
#include <iostream>
#include <string>
#include <set>
using namespace std;

int main() {
    // Word Break: F[i] = có thể tách s[0..i) thành các từ trong từ điển
    string s = "leetcode";
    set<string> dict = {"leet", "code"};
    int n = s.size();
    bool F[100] = {};
    F[0] = true;
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < i && !F[i]; j++)
            if (F[j] && dict.count(s.substr(j, i - j))) F[i] = true;
    cout << F[n] << endl;                        // 1

    // Decode Ways: 'A'=1 ... 'Z'=26
    string d = "226"; int m = d.size();
    long long G[100] = {};
    G[0] = 1;
    for (int i = 1; i <= m; i++) {
        if (d[i-1] != '0') G[i] += G[i-1];
        if (i >= 2) {
            int v = (d[i-2] - '0') * 10 + (d[i-1] - '0');
            if (v >= 10 && v <= 26) G[i] += G[i-2];
        }
    }
    cout << G[m] << endl;                        // 3
    return 0;
}
```

---

# 4. NHÓM 3 – CÁI TÚI VÀ CÁC BIẾN THỂ

## Dạng 3.1: Cái túi 0/1 (hai chiều, có truy vết)

`F[i][w] = max(F[i-1][w], F[i-1][w - a[i]] + c[i])`. O(n·W).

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
    cout << F[n][B] << endl;                     // 10
    int w = B;
    for (int i = n; i >= 1; i--)
        if (F[i][w] != F[i - 1][w]) { cout << "Chon do vat " << i << endl; w -= A[i]; }
    return 0;
}
```

**Tối ưu một chiều** (duyệt `w` **giảm dần**):

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n = 4, B = 8, A[] = {0, 2, 3, 4, 5}, C[] = {0, 3, 4, 5, 6}, f[100] = {};
    for (int i = 1; i <= n; i++)
        for (int w = B; w >= A[i]; w--) f[w] = max(f[w], f[w - A[i]] + C[i]);
    cout << f[B] << endl;                        // 10
    return 0;
}
```

## Dạng 3.2: Cái túi không giới hạn số lần (Unbounded Knapsack)

Mỗi loại dùng **nhiều lần** → duyệt `w` **tăng dần**.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n = 3, W = 8, w[] = {1, 3, 4}, v[] = {10, 40, 50}, f[100] = {};
    for (int i = 0; i < n; i++)
        for (int x = w[i]; x <= W; x++) f[x] = max(f[x], f[x - w[i]] + v[i]);
    cout << f[W] << endl;                        // 100
    return 0;
}
```

## Dạng 3.3: Cái túi có giới hạn số lượng (Bounded) – tách nhị phân

Tách `cnt` thành các gói 1, 2, 4, ..., phần dư → bài 0/1 với O(Σ log cnt) đồ vật.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int W = 10, n = 2, w[] = {2, 3}, v[] = {3, 4}, cnt[] = {3, 2};
    vector<pair<int,int>> goi;                   // (trọng lượng, giá trị)
    for (int i = 0; i < n; i++) {
        int c = cnt[i];
        for (int k = 1; c > 0; k *= 2) {
            int t = min(k, c);
            goi.push_back({w[i] * t, v[i] * t});
            c -= t;
        }
    }
    vector<int> f(W + 1, 0);
    for (auto &g : goi)
        for (int x = W; x >= g.first; x--) f[x] = max(f[x], f[x - g.first] + g.second);
    cout << f[W] << endl;                        // 14
    return 0;
}
```

## Dạng 3.4: Subset Sum, Partition, đếm tập con, Target Sum

```cpp
#include <iostream>
using namespace std;

int main() {
    // (a) Tồn tại tập con có tổng S?
    int a[] = {3, 34, 4, 12, 5, 2}, n = 6, S = 9;
    bool ok[1000] = {};
    ok[0] = true;
    for (int i = 0; i < n; i++)
        for (int s = S; s >= a[i]; s--) ok[s] = ok[s] || ok[s - a[i]];
    cout << ok[S] << endl;                       // 1 (4 + 5)

    // (b) Chia mảng thành hai phần bằng tổng? ({1,5,11,5})
    int b[] = {1, 5, 11, 5}, m = 4, T = 0;
    for (int x : b) T += x;
    bool p[1000] = {};
    p[0] = true;
    if (T % 2 == 0)
        for (int i = 0; i < m; i++)
            for (int s = T / 2; s >= b[i]; s--) p[s] = p[s] || p[s - b[i]];
    cout << (T % 2 == 0 && p[T / 2]) << endl;    // 1

    // (c) Đếm số tập con có tổng bằng 10 trong {2,3,5,6,8,10}
    int c[] = {2, 3, 5, 6, 8, 10}, k = 6, R = 10;
    long long dem[1000] = {};
    dem[0] = 1;
    for (int i = 0; i < k; i++)
        for (int s = R; s >= c[i]; s--) dem[s] += dem[s - c[i]];
    cout << dem[R] << endl;                      // 3

    // (d) Target Sum: gán +/- cho các số để tổng = target. {1,1,1,1,1}, target = 3
    int d[] = {1, 1, 1, 1, 1}, q = 5, target = 3, tong = 5;
    int need = (tong + target) / 2;              // tập P có tổng (tong + target) / 2
    long long g[100] = {};
    g[0] = 1;
    if ((tong + target) % 2 == 0)
        for (int i = 0; i < q; i++)
            for (int s = need; s >= d[i]; s--) g[s] += g[s - d[i]];
    cout << g[need] << endl;                     // 5
    return 0;
}
```

## Dạng 3.5: Đổi tiền – ít tờ nhất, đếm tổ hợp, đếm hoán vị

Thứ tự hai vòng lặp **quyết định** bài toán:

| Bài toán | Vòng ngoài | Vòng trong |
|---|---|---|
| Ít tờ nhất | tổng `s` (hoặc mệnh giá, đều được) | mệnh giá / tổng |
| Đếm **tổ hợp** (không phân biệt thứ tự) | **mệnh giá** | tổng `s` tăng dần |
| Đếm **hoán vị** (phân biệt thứ tự) | **tổng** `s` | mệnh giá |

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int c[] = {1, 3, 4}, k = 3, S = 6;
    int INF = 1e9, F[100], G[100] = {}, H[100] = {};

    F[0] = 0;                                    // ít tờ nhất
    for (int s = 1; s <= S; s++) {
        F[s] = INF;
        for (int i = 0; i < k; i++)
            if (s >= c[i] && F[s - c[i]] != INF) F[s] = min(F[s], F[s - c[i]] + 1);
    }
    cout << F[S] << endl;                        // 2

    G[0] = 1;                                    // tổ hợp
    for (int i = 0; i < k; i++)
        for (int s = c[i]; s <= S; s++) G[s] += G[s - c[i]];
    cout << G[S] << endl;                        // 4

    H[0] = 1;                                    // hoán vị
    for (int s = 1; s <= S; s++)
        for (int i = 0; i < k; i++) if (s >= c[i]) H[s] += H[s - c[i]];
    cout << H[S] << endl;                        // 9
    return 0;
}
```

## Dạng 3.6: Cắt thanh (Rod Cutting)

`F[n] = max_{1≤j≤n} (price[j] + F[n - j])` – cái túi không giới hạn với "trọng lượng" là độ dài.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int p[] = {0, 1, 5, 8, 9, 10, 17, 17, 20}, n = 8, F[20] = {};
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= i; j++) F[i] = max(F[i], p[j] + F[i - j]);
    cout << F[n] << endl;                        // 22 (cắt 2 + 6)
    return 0;
}
```

## Dạng 3.7: Phân hoạch số tự nhiên (đếm cách chia n thành tổng các số ≤ m)

`F[m][v] = F[m-1][v] + (m ≤ v ? F[m][v-m] : 0)`; `F[0][0] = 1`.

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
    cout << F[n][n] << endl;                     // 7
    return 0;
}
```

---

# 5. NHÓM 4 – QHĐ TRÊN LƯỚI

## Dạng 4.1: Đường đi có tổng nhỏ nhất / lớn nhất (chỉ đi phải hoặc xuống)

`F[i][j] = a[i][j] + min(F[i-1][j], F[i][j-1])`.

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
    cout << F[n-1][m-1] << endl;                 // 7
    return 0;
}
```

## Dạng 4.2: Đếm đường đi (có chướng ngại)

```cpp
#include <iostream>
using namespace std;

int main() {
    int a[3][3] = {{0,0,0},{0,1,0},{0,0,0}}, n = 3, m = 3;     // 1 = chướng ngại
    long long F[3][3] = {};
    F[0][0] = a[0][0] ? 0 : 1;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            if (a[i][j]) { F[i][j] = 0; continue; }
            if (i > 0) F[i][j] += F[i-1][j];
            if (j > 0) F[i][j] += F[i][j-1];
        }
    cout << F[n-1][m-1] << endl;                 // 2
    return 0;
}
```

## Dạng 4.3: Tam giác số (đi từ đỉnh xuống đáy, mỗi bước xuống 2 ô kề)

Làm **từ đáy lên** để không cần xét biên: `F[i][j] = a[i][j] + min(F[i+1][j], F[i+1][j+1])`.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int t[4][4] = {{2},{3,4},{6,5,7},{4,1,8,3}}, n = 4;
    for (int i = n - 2; i >= 0; i--)
        for (int j = 0; j <= i; j++) t[i][j] += min(t[i+1][j], t[i+1][j+1]);
    cout << t[0][0] << endl;                     // 11 (2+3+5+1)
    return 0;
}
```

## Dạng 4.4: Hình vuông lớn nhất toàn số 1 (Maximal Square)

`F[i][j] = 1 + min(F[i-1][j], F[i][j-1], F[i-1][j-1])` nếu `a[i][j] = 1`.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a[4][5] = {{1,0,1,0,0},{1,0,1,1,1},{1,1,1,1,1},{1,0,0,1,0}}, n = 4, m = 5;
    int F[5][6] = {}, best = 0;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            if (a[i-1][j-1]) {
                F[i][j] = 1 + min({F[i-1][j], F[i][j-1], F[i-1][j-1]});
                best = max(best, F[i][j]);
            }
    cout << best * best << endl;                 // 4 (cạnh 2)
    return 0;
}
```

---

# 6. NHÓM 5 – QHĐ TRÊN ĐOẠN (INTERVAL DP)

**Dấu hiệu**: trạng thái là đoạn `[i, j]`; chuyển bằng cách **chọn điểm tách `k`** (`i ≤ k < j`) hoặc bỏ đầu/cuối. Duyệt theo **độ dài đoạn tăng dần**. Thường O(n³).

## Dạng 5.1: Nhân dãy ma trận (Matrix Chain Multiplication)

`F[i][j] = min_k (F[i][k] + F[k+1][j] + p[i-1]·p[k]·p[j])`.

```cpp
#include <iostream>
#include <climits>
using namespace std;

int main() {
    int p[] = {40, 20, 30, 10, 30}, n = 4;       // 4 ma trận: 40x20, 20x30, 30x10, 10x30
    int F[10][10] = {};
    for (int len = 2; len <= n; len++)
        for (int i = 1; i + len - 1 <= n; i++) {
            int j = i + len - 1;
            F[i][j] = INT_MAX;
            for (int k = i; k < j; k++)
                F[i][j] = min(F[i][j], F[i][k] + F[k+1][j] + p[i-1] * p[k] * p[j]);
        }
    cout << F[1][n] << endl;                     // 26000
    return 0;
}
```

## Dạng 5.2: Cắt xâu thành các xâu đối xứng với số lần cắt ít nhất

```cpp
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    string s = "aab"; int n = s.size();
    bool pal[20][20] = {};
    for (int i = n - 1; i >= 0; i--)
        for (int j = i; j < n; j++)
            pal[i][j] = (s[i] == s[j]) && (j - i < 3 || pal[i+1][j-1]);
    int cut[20];                                  // cut[i] = số lần cắt ít nhất cho s[0..i]
    for (int i = 0; i < n; i++) {
        if (pal[0][i]) { cut[i] = 0; continue; }
        cut[i] = i;
        for (int j = 1; j <= i; j++) if (pal[j][i]) cut[i] = min(cut[i], cut[j-1] + 1);
    }
    cout << cut[n - 1] << endl;                  // 1 ("aa" | "b")
    return 0;
}
```

## Dạng 5.3: Trò chơi lấy hai đầu (Predict the Winner / Stone Game)

`F[l][r]` = hiệu số điểm (người đi − người kia) lớn nhất trên đoạn `[l, r]` = `max(a[l] − F[l+1][r], a[r] − F[l][r−1])`.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int a[] = {1, 5, 2}, n = 3, F[10][10] = {};
    for (int i = 0; i < n; i++) F[i][i] = a[i];
    for (int len = 2; len <= n; len++)
        for (int l = 0; l + len - 1 < n; l++) {
            int r = l + len - 1;
            F[l][r] = max(a[l] - F[l+1][r], a[r] - F[l][r-1]);
        }
    cout << F[0][n-1] << endl;                   // -2 (người đi trước thua)
    return 0;
}
```

---

# 7. NHÓM 6 – QHĐ BITMASK

**Dấu hiệu**: `n ≤ 20` và cần biết **tập các phần tử đã dùng**; trạng thái `F[mask][...]`. Độ phức tạp O(2ⁿ · n) hoặc O(2ⁿ · n²).

## Dạng 6.1: Người du lịch (TSP) – O(2ⁿ · n²)

`F[mask][i]` = chi phí nhỏ nhất đi qua các thành phố trong `mask`, kết thúc ở `i` (xuất phát từ 0).

```cpp
#include <iostream>
#include <climits>
#include <algorithm>
using namespace std;

int n = 4, c[4][4] = {{0,10,15,20},{10,0,35,25},{15,35,0,30},{20,25,30,0}};
int F[1 << 4][4];

int main() {
    const int INF = INT_MAX / 2;
    for (int m = 0; m < (1 << n); m++) for (int i = 0; i < n; i++) F[m][i] = INF;
    F[1][0] = 0;
    for (int mask = 1; mask < (1 << n); mask++)
        for (int i = 0; i < n; i++) {
            if (!(mask >> i & 1) || F[mask][i] >= INF) continue;
            for (int j = 0; j < n; j++) {
                if (mask >> j & 1) continue;
                int nm = mask | (1 << j);
                F[nm][j] = min(F[nm][j], F[mask][i] + c[i][j]);
            }
        }
    int best = INF;
    for (int i = 1; i < n; i++) best = min(best, F[(1 << n) - 1][i] + c[i][0]);
    cout << best << endl;                        // 80
    return 0;
}
```

## Dạng 6.2: Bài toán phân công (Assignment) – O(2ⁿ · n)

`F[mask]` = chi phí nhỏ nhất khi `popcount(mask)` người đầu đã nhận các việc trong `mask`.

```cpp
#include <iostream>
#include <climits>
#include <algorithm>
using namespace std;

int main() {
    int n = 4, c[4][4] = {{9,2,7,8},{6,4,3,7},{5,8,1,8},{7,6,9,4}};
    const int INF = INT_MAX / 2;
    int F[1 << 4];
    fill(F, F + (1 << n), INF);
    F[0] = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (F[mask] >= INF) continue;
        int i = __builtin_popcount(mask);        // người tiếp theo
        if (i >= n) continue;
        for (int j = 0; j < n; j++)
            if (!(mask >> j & 1)) F[mask | (1 << j)] = min(F[mask | (1 << j)], F[mask] + c[i][j]);
    }
    cout << F[(1 << n) - 1] << endl;             // 13
    return 0;
}
```

## Dạng 6.3: Đếm tập con và tổng trên mọi tập con (SOS – sum over subsets)

`G[mask] = Σ f[sub]` với `sub ⊆ mask`, tính O(2ⁿ · n).

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 3;
    long long f[1 << 3] = {1, 2, 3, 4, 5, 6, 7, 8};
    for (int i = 0; i < n; i++)
        for (int mask = 0; mask < (1 << n); mask++)
            if (mask >> i & 1) f[mask] += f[mask ^ (1 << i)];
    for (int m = 0; m < (1 << n); m++) cout << f[m] << " ";    // 1 3 4 10 6 14 16 36
    cout << endl;
    return 0;
}
```

---

# 8. NHÓM 7 – QHĐ CHỮ SỐ (DIGIT DP)

**Dấu hiệu**: "đếm số trong `[0, N]` (hoặc `[L, R]`) thoả điều kiện về các chữ số" với N rất lớn (10¹⁸). Trạng thái: `(vị trí, thông tin tích luỹ, cờ tight)`. Đáp án đoạn `[L, R]` = `f(R) − f(L − 1)`.

## Dạng 7.1: Đếm số trong [0, N] có tổng chữ số bằng S

```cpp
#include <iostream>
#include <string>
#include <cstring>
using namespace std;

string s; int S, n;
long long memo[20][200][2];

long long f(int pos, int sum, bool tight) {
    if (sum > S) return 0;
    if (pos == n) return sum == S;
    long long &r = memo[pos][sum][tight];
    if (r != -1) return r;
    r = 0;
    int lim = tight ? s[pos] - '0' : 9;
    for (int d = 0; d <= lim; d++) r += f(pos + 1, sum + d, tight && d == lim);
    return r;
}
int main() {
    s = "100"; S = 5; n = s.size();
    memset(memo, -1, sizeof(memo));
    cout << f(0, 0, true) << endl;               // 6 (5, 14, 23, 32, 41, 50)
    return 0;
}
```

---

# 9. NHÓM 8 – QHĐ TRÊN CÂY VÀ DAG

## Dạng 8.1: Tập độc lập có trọng số lớn nhất trên cây (House Robber III)

`F[u][0]` = max khi **không** chọn u; `F[u][1]` = max khi **chọn** u.
`F[u][0] = Σ max(F[v][0], F[v][1])`; `F[u][1] = w[u] + Σ F[v][0]`.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> ke[20];
int w[] = {0, 3, 2, 3, 3, 1}, F[20][2];

void dfs(int u, int cha) {
    F[u][0] = 0; F[u][1] = w[u];
    for (int v : ke[u]) {
        if (v == cha) continue;
        dfs(v, u);
        F[u][0] += max(F[v][0], F[v][1]);
        F[u][1] += F[v][0];
    }
}
int main() {
    int e[][2] = {{1,2},{1,3},{2,4},{2,5}};
    for (auto &p : e) { ke[p[0]].push_back(p[1]); ke[p[1]].push_back(p[0]); }
    dfs(1, 0);
    cout << max(F[1][0], F[1][1]) << endl;       // 7
    return 0;
}
```

## Dạng 8.2: Đường kính cây (đường đi dài nhất) bằng QHĐ

`down[u]` = độ dài đường đi xuống dài nhất từ u; kết hợp hai nhánh dài nhất tại u.

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> ke[20];
int down[20], dk = 0;

void dfs(int u, int cha) {
    int m1 = 0, m2 = 0;
    for (int v : ke[u]) {
        if (v == cha) continue;
        dfs(v, u);
        int d = down[v] + 1;
        if (d > m1) { m2 = m1; m1 = d; } else if (d > m2) m2 = d;
    }
    down[u] = m1;
    dk = max(dk, m1 + m2);
}
int main() {
    int e[][2] = {{1,2},{1,3},{2,4},{2,5},{5,6}};
    for (auto &p : e) { ke[p[0]].push_back(p[1]); ke[p[1]].push_back(p[0]); }
    dfs(1, 0);
    cout << dk << endl;                          // 4 (3-1-2-5-6)
    return 0;
}
```

## Dạng 8.3: Đếm đường đi và đường đi dài nhất trên DAG

DAG → có thứ tự topo → QHĐ theo thứ tự đó. Dùng DFS + memo.

```cpp
#include <iostream>
#include <vector>
#include <cstring>
#include <algorithm>
using namespace std;

vector<int> ke[20];
long long dem[20]; int dai[20];
bool xong[20];

void dfs(int u, int dich) {                      // đếm đường u -> dich và đường dài nhất (số cạnh)
    if (xong[u]) return;
    xong[u] = true;
    if (u == dich) { dem[u] = 1; dai[u] = 0; return; }
    dem[u] = 0; dai[u] = -1000000;
    for (int v : ke[u]) {
        dfs(v, dich);
        dem[u] += dem[v];
        dai[u] = max(dai[u], dai[v] + 1);
    }
}
int main() {
    int e[][2] = {{1,2},{1,3},{2,4},{3,4},{4,5},{1,5}};
    for (auto &p : e) ke[p[0]].push_back(p[1]);
    dfs(1, 5);
    cout << dem[1] << " " << dai[1] << endl;     // 3 3  (3 đường đi; đường dài nhất có 3 cạnh: 1-2-4-5)
    return 0;
}
```

> Với đồ thị bất kỳ, **Floyd–Warshall** (O(V³)) và **Bellman–Ford** (O(V·E)) cũng là QHĐ: `d[k][i][j]` = đường ngắn nhất i→j chỉ qua các đỉnh trung gian ≤ k; `d[t][v]` = đường ngắn nhất dùng tối đa t cạnh.

---

# 10. NHÓM 9 – QHĐ MÁY TRẠNG THÁI VÀ ĐẾM TỔ HỢP

## Dạng 9.1: Mua bán cổ phiếu có thời gian nghỉ (state machine)

Ba trạng thái mỗi ngày: **hold** (đang giữ), **sold** (vừa bán hôm nay), **rest** (không giữ, không vừa bán).

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int p[] = {1, 2, 3, 0, 2}, n = 5;
    int hold = -p[0], sold = 0, rest = 0;
    for (int i = 1; i < n; i++) {
        int truocSold = sold;
        sold = hold + p[i];
        hold = max(hold, rest - p[i]);
        rest = max(rest, truocSold);
    }
    cout << max(sold, rest) << endl;             // 3
    return 0;
}
```

## Dạng 9.2: Tổ hợp (tam giác Pascal) và số Catalan

- Pascal: `C[n][k] = C[n-1][k-1] + C[n-1][k]` – tránh tràn số khi tính trực tiếp giai thừa.
- Catalan: `Cat[n] = Σ Cat[i]·Cat[n-1-i]` (số dãy ngoặc hợp lệ, số cây nhị phân n nút, số cách chia đa giác...).

```cpp
#include <iostream>
using namespace std;

int main() {
    const long long MOD = 1000000007;
    long long C[100][100] = {};
    for (int i = 0; i < 100; i++) {
        C[i][0] = 1;
        for (int j = 1; j <= i; j++) C[i][j] = (C[i-1][j-1] + C[i-1][j]) % MOD;
    }
    cout << C[10][3] << endl;                    // 120

    long long cat[20] = {1};
    for (int n = 1; n < 20; n++)
        for (int i = 0; i < n; i++) cat[n] += cat[i] * cat[n - 1 - i];
    cout << cat[5] << endl;                      // 42
    return 0;
}
```

---

# 11. BẢNG NHẬN DẠNG ĐỀ BÀI

| Dấu hiệu trong đề | Mô hình QHĐ | Nhóm |
|---|---|---|
| "Có bao nhiêu cách…" với bước 1, 2, 3… | `F[i] = Σ F[i - bước]` | 1.1 |
| "Chọn các phần tử **không kề nhau**, tổng lớn nhất" | `max(F[i-1], F[i-2] + a[i])` | 1.2 |
| "Đoạn liên tiếp có tổng/tích lớn nhất" | Kadane (giữ max/min) | 1.3, 1.4 |
| "Dãy con tăng dài nhất", số dãy con tăng | LIS (O(n²) / O(n log n)) | 2.1–2.3 |
| "Hai xâu/dãy": dãy con chung, chỉnh sửa | bảng `F[i][j]` | 2.4–2.6 |
| "Đối xứng (palindrome)" | `F[i][j]` trên đoạn | 2.7, 5.2 |
| "Tách xâu theo từ điển", "giải mã" | `F[i]` theo vị trí cắt | 2.8 |
| "Chọn đồ vật, sức chứa W, mỗi vật ≤ 1 lần" | cái túi 0/1 | 3.1 |
| "Mỗi loại dùng nhiều lần" (đổi tiền, cắt thanh) | cái túi không giới hạn | 3.2, 3.5, 3.6 |
| "Có tập con tổng S?", "chia đều", gán dấu +/- | subset sum | 3.4 |
| "Đếm số cách đổi tiền" | tổ hợp (mệnh giá ngoài) / hoán vị (tổng ngoài) | 3.5 |
| "Lưới, chỉ đi phải/xuống" | `F[i][j]` từ ô trên và trái | 4 |
| "Chia đoạn, chọn điểm tách tối ưu", "lấy hai đầu" | interval DP, O(n³) | 5 |
| n ≤ 20, "đã dùng tập nào" (TSP, phân công) | bitmask DP | 6 |
| "Đếm số trong [L, R] có tính chất chữ số", N ≤ 10¹⁸ | digit DP | 7 |
| "Cây: chọn/không chọn nút", đường kính | DP trên cây (DFS) | 8.1, 8.2 |
| "Đồ thị không chu trình: đếm/đường dài nhất" | DP theo thứ tự topo | 8.3 |
| "Nhiều trạng thái luân phiên theo ngày" (giữ, bán, nghỉ) | state machine | 9.1 |
| "Đếm tổ hợp mod p", số Catalan | Pascal / Catalan | 9.2 |

**Cách nghĩ khi gặp bài lạ**
1. Viết lời giải **vét cạn đệ quy**; xác định các tham số thật sự thay đổi → đó là **trạng thái**.
2. Thêm **memo** (top-down). Nếu chạy đủ nhanh là xong.
3. Chuyển sang **bảng** (bottom-up) và rút gọn bộ nhớ nếu cần.
4. Nếu số trạng thái quá lớn: tìm cách **bỏ bớt chiều** (bất biến), đổi **vai trò giá trị ↔ trạng thái** (ví dụ cái túi với W rất lớn nhưng tổng giá trị nhỏ: `F[giá trị] = trọng lượng nhỏ nhất`), hoặc tối ưu chuyển trạng thái (`lower_bound`, deque đơn điệu, tiền tố).

---

# 12. LỖI SINH VIÊN HAY MẮC

1. **Quên cơ sở**: `F[0][0] = 1` (đếm), `F[0][w] = 0` (cái túi), `F[i][0] = i` (edit distance), `F[0] = INF` hay `0` cho đúng bài.
2. **Sai chiều duyệt trong mảng 1 chiều của cái túi**: 0/1 phải duyệt `w` **giảm dần** (nếu tăng dần thành cái túi không giới hạn).
3. **Đổi tiền – đếm cách**: đổi thứ tự hai vòng lặp → đếm hoán vị thay vì tổ hợp (và ngược lại).
4. **Dùng `INT_MAX` rồi cộng thêm** → tràn số. Dùng `INF = 1e9` và kiểm tra `F[x] != INF` trước khi cộng.
5. **Không `% MOD` kịp thời** hoặc `% MOD` rồi trừ thành số âm (cộng thêm `MOD` trước khi lấy dư).
6. **Lệch chỉ số 0-based / 1-based** trong xâu (`a[i-1]` ↔ `F[i]`).
7. **LIS**: nhầm tăng **ngặt** (`lower_bound`) và **không giảm** (`upper_bound`); quên LIS "kết thúc tại i" khác "LIS trong `a[0..i]`" – đáp án là `max L[i]`.
8. **LCS vs Longest Common Substring**: khi hai ký tự khác nhau, LCS lấy `max(F[i-1][j], F[i][j-1])`, còn xâu con liên tiếp đặt `F = 0`.
9. **Interval DP**: duyệt `i`, `j` theo thứ tự thông thường thay vì **theo độ dài đoạn** → dùng trạng thái chưa tính.
10. **Bitmask**: dùng `1 << n` với `n ≥ 31` (tràn `int`; dùng `1LL`), quên điều kiện `mask >> i & 1` (ưu tiên toán tử: dùng ngoặc `(mask >> i) & 1`).
11. **Truy vết sai**: so sánh `F[i][w] != F[i-1][w]` đúng cho cái túi, nhưng với LCS phải xét cả ba hướng; mảng đã bị **ghi đè** (tối ưu bộ nhớ) thì **không truy vết được**.
12. **Mảng lăn bị ghi đè sớm**: cập nhật `F[j]` trong khi `F[j]` cũ còn cần cho `F[j+1]` → cần duyệt đúng chiều hoặc dùng mảng phụ.
13. **Khởi tạo `memo` bằng `0` khi `0` là kết quả hợp lệ** → không phân biệt "chưa tính"; dùng `-1`.
14. **Đệ quy sâu** (n ~ 10⁵–10⁶) gây tràn stack; chuyển bottom-up.
15. **Dùng tham lam thay QHĐ** (đổi tiền {1,3,4}, cái túi 0/1 theo đơn giá) – xem mục phản ví dụ trong tài liệu tham lam.
16. **Không xét bài có thể giảm chiều**: bảng `10⁴ × 10⁴` quá lớn, nhưng chỉ cần hàng trước → dùng hai hàng.

---

## Tài liệu tham khảo

- Nguyễn Duy Phương, Nguyễn Mạnh Sơn. *Bài giảng Cấu trúc dữ liệu và giải thuật*, mục 2.7 (Quy hoạch động). Học viện Công nghệ Bưu chính Viễn thông, 2020.
- Cormen, Leiserson, Rivest, Stein. *Introduction to Algorithms*, chương Dynamic Programming.
- Kleinberg, Tardos. *Algorithm Design*, chương Dynamic Programming.
- Halim. *Competitive Programming* (phần Dynamic Programming).
