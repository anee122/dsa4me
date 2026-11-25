# TỔNG HỢP CÁC DẠNG BÀI QUAY LUI VÀ NHÁNH CẬN (C++)

> Mỗi dạng gồm: **nhận dạng → mô hình hoá → độ phức tạp → code mẫu C++ hoàn chỉnh**.
> Code viết theo phong cách C-style (mảng toàn cục, hàm `Try`, `in`...), mỗi đoạn là một chương trình độc lập, đã biên dịch thử với `g++ -std=c++17`.

## Mục lục

- **Phần A. Quay lui (Backtracking)**
  - A.1 Khung tổng quát · A.2 Các dạng liệt kê cơ bản · A.3 Bài toán ràng buộc · A.4 Bài toán trên lưới/đồ thị · A.5 Tối ưu bằng quay lui · A.6 Kỹ thuật cắt tỉa
- **Phần B. Nhánh cận (Branch and Bound)**
  - B.1 Khung tổng quát và các loại cận · B.2 Cái túi · B.3 Người du lịch · B.4 Bài toán phân công · B.5 Tô màu tối thiểu · B.6 Đóng thùng · B.7 Đường đi ngắn nhất trên lưới · B.8 Duyệt theo best-first
- **Phần C. So sánh, nhận dạng đề, lỗi hay mắc**

---

# PHẦN A. QUAY LUI (BACKTRACKING)

## A.1 Khung tổng quát

**Ý tưởng**: xây dựng nghiệm `x[1..n]` từng thành phần một; tại bước `i` thử lần lượt từng giá trị ứng viên; nếu hợp lệ thì ghi nhận, đệ quy sang bước `i+1`; khi quay về thì **huỷ ghi nhận** (hoàn trạng thái) để thử giá trị khác. Về bản chất là **duyệt DFS trên cây không gian trạng thái**.

```
void Try(int i) {
    for (mỗi giá trị v ứng viên của x[i]) {
        if (chấp nhận được(i, v)) {
            x[i] = v;  cập nhật trạng thái;
            if (i == n) ghi nhận nghiệm;
            else Try(i + 1);
            hoàn trạng thái;                 // quay lui
        }
    }
}
```

**Ba loại yêu cầu và cách sửa khung**

| Yêu cầu | Cách xử lý |
|---|---|
| Liệt kê **tất cả** nghiệm | `in()` khi `i == n` |
| **Đếm** nghiệm | `dem++` khi `i == n` |
| Tìm **một** nghiệm (dừng sớm) | biến cờ `found`; `if (found) return;` đầu `Try` |
| **Tối ưu** (min/max) | so sánh và cập nhật `best` khi `i == n` (thêm cắt tỉa → nhánh cận) |

**Độ phức tạp**: xấu nhất bằng kích thước cây trạng thái (2ⁿ, n!, kⁿ...). Cắt tỉa tốt có thể giảm hàng nghìn lần nhưng không đổi cận xấu nhất.

**Bốn câu hỏi khi mô hình hoá bài toán**
1. `x[i]` biểu diễn gì và nhận giá trị trong tập nào?
2. Điều kiện nào để gán `x[i] = v` mà không vi phạm ràng buộc với `x[1..i-1]`?
3. Cần những mảng đánh dấu nào để kiểm tra điều kiện ở O(1)?
4. Khi nào thì cấu hình là một nghiệm đầy đủ (`i == n` hay điều kiện khác)?

---

## A.2 Các dạng liệt kê cơ bản

### Dạng 1: Xâu nhị phân độ dài n (và xâu trên bảng chữ cái k ký tự)

```cpp
#include <iostream>
using namespace std;

int n = 3, x[100];

void in() { for (int i = 1; i <= n; i++) cout << x[i]; cout << endl; }
void Try(int i) {
    for (int v = 0; v <= 1; v++) {
        x[i] = v;
        if (i == n) in(); else Try(i + 1);
    }
}
int main() { Try(1); return 0; }
```

### Dạng 2: Tổ hợp chập k của n (không lặp, tăng dần)

Ràng buộc `x[i-1] < x[i] ≤ n - k + i`. Số tổ hợp C(n,k).

```cpp
#include <iostream>
using namespace std;

int n = 5, k = 3, x[100];

void Try(int i) {
    for (int v = x[i - 1] + 1; v <= n - k + i; v++) {
        x[i] = v;
        if (i == k) { for (int j = 1; j <= k; j++) cout << x[j] << " "; cout << endl; }
        else Try(i + 1);
    }
}
int main() { x[0] = 0; Try(1); return 0; }
```

### Dạng 3: Hoán vị của n phần tử

```cpp
#include <iostream>
using namespace std;

int n = 3, x[100];
bool daDung[100];

void Try(int i) {
    for (int v = 1; v <= n; v++) {
        if (daDung[v]) continue;
        x[i] = v; daDung[v] = true;
        if (i == n) { for (int j = 1; j <= n; j++) cout << x[j] << " "; cout << endl; }
        else Try(i + 1);
        daDung[v] = false;                  // quay lui
    }
}
int main() { Try(1); return 0; }
```

### Dạng 4: Chỉnh hợp chập k của n (có thứ tự, không lặp)

Giống hoán vị nhưng dừng ở `i == k`. Số chỉnh hợp A(n,k) = n!/(n-k)!.

```cpp
#include <iostream>
using namespace std;

int n = 4, k = 2, x[100];
bool daDung[100];

void Try(int i) {
    for (int v = 1; v <= n; v++) {
        if (daDung[v]) continue;
        x[i] = v; daDung[v] = true;
        if (i == k) { for (int j = 1; j <= k; j++) cout << x[j] << " "; cout << endl; }
        else Try(i + 1);
        daDung[v] = false;
    }
}
int main() { Try(1); return 0; }
```

### Dạng 5: Chỉnh hợp lặp / tích Descartes (mỗi vị trí có tập giá trị riêng)

Ví dụ: sinh mọi mã gồm 3 ký tự, ký tự thứ i lấy từ tập `s[i]`.

```cpp
#include <iostream>
#include <string>
using namespace std;

string s[] = {"", "ab", "xyz", "01"};
int n = 3;
char x[10];

void Try(int i) {
    for (char c : s[i]) {
        x[i] = c;
        if (i == n) { for (int j = 1; j <= n; j++) cout << x[j]; cout << endl; }
        else Try(i + 1);
    }
}
int main() { Try(1); return 0; }
```

### Dạng 6: Phân hoạch số tự nhiên n thành tổng không tăng

`x[i] ≤ x[i-1]` và tổng còn lại phải ≥ 0.

```cpp
#include <iostream>
using namespace std;

int n = 5, x[100];

void in(int k) {
    for (int i = 1; i <= k; i++) cout << x[i] << (i < k ? "+" : "");
    cout << endl;
}
void Try(int i, int conLai) {
    for (int v = min(x[i - 1], conLai); v >= 1; v--) {
        x[i] = v;
        if (v == conLai) in(i);
        else Try(i + 1, conLai - v);
    }
}
int main() { x[0] = n; Try(1, n); return 0; }
```

### Dạng 7: Sinh dãy ngoặc hợp lệ

Chỉ đặt `(` khi còn dư, chỉ đặt `)` khi số `)` < số `(` đã đặt. Số dãy là số Catalan.

```cpp
#include <iostream>
#include <string>
using namespace std;

int n = 3;
void Try(string s, int mo, int dong) {
    if ((int)s.size() == 2 * n) { cout << s << endl; return; }
    if (mo < n) Try(s + "(", mo + 1, dong);
    if (dong < mo) Try(s + ")", mo, dong + 1);
}
int main() { Try("", 0, 0); return 0; }
```

### Dạng 8: Sinh tập con (mỗi phần tử chọn / không chọn)

```cpp
#include <iostream>
using namespace std;

int n = 3, a[] = {0, 10, 20, 30}, x[100];

void Try(int i) {
    if (i > n) {
        cout << "{ ";
        for (int j = 1; j <= n; j++) if (x[j]) cout << a[j] << " ";
        cout << "}" << endl;
        return;
    }
    x[i] = 0; Try(i + 1);
    x[i] = 1; Try(i + 1);
}
int main() { Try(1); return 0; }
```

### Dạng 9: Hoán vị / tập con có phần tử trùng (bỏ kết quả lặp)

Sắp xếp trước; khi gán, bỏ qua giá trị bằng giá trị đã thử trước đó **ở cùng vị trí**.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

int n = 4, a[] = {1, 1, 2, 2}, x[10];
bool daDung[10];

void Try(int i) {
    if (i == n) { for (int j = 0; j < n; j++) cout << x[j]; cout << endl; return; }
    for (int v = 0; v < n; v++) {
        if (daDung[v]) continue;
        if (v > 0 && a[v] == a[v - 1] && !daDung[v - 1]) continue;   // bỏ trùng
        daDung[v] = true; x[i] = a[v];
        Try(i + 1);
        daDung[v] = false;
    }
}
int main() { sort(a, a + n); Try(0); return 0; }       // 6 hoán vị phân biệt
```

---

## A.3 Bài toán có ràng buộc

### Dạng 10: N quân Hậu

Mỗi hàng đúng một quân, `x[i]` = cột của quân ở hàng i. Ba mảng đánh dấu: cột, đường chéo chính (`i - j + n`), đường chéo phụ (`i + j`) → kiểm tra O(1).

```cpp
#include <iostream>
using namespace std;

int n = 8, x[20], dem = 0;
bool cot[20], cheo1[40], cheo2[40];

void Try(int i) {
    for (int j = 1; j <= n; j++) {
        if (cot[j] || cheo1[i - j + n] || cheo2[i + j]) continue;
        x[i] = j;
        cot[j] = cheo1[i - j + n] = cheo2[i + j] = true;
        if (i == n) dem++; else Try(i + 1);
        cot[j] = cheo1[i - j + n] = cheo2[i + j] = false;
    }
}
int main() { Try(1); cout << dem << endl; return 0; }    // 92
```

**Bản bitmask (nhanh hơn nhiều, thường dùng khi thi)**

```cpp
#include <iostream>
using namespace std;

int n = 10, full, dem = 0;
void Try(int cot, int c1, int c2) {
    if (cot == full) { dem++; return; }
    int trong = full & ~(cot | c1 | c2);
    while (trong) {
        int bit = trong & -trong;                 // bit thấp nhất
        trong -= bit;
        Try(cot | bit, (c1 | bit) << 1 & full, (c2 | bit) >> 1);
    }
}
int main() { full = (1 << n) - 1; Try(0, 0, 0); cout << dem << endl; return 0; }   // 724
```

### Dạng 11: Tập con có tổng bằng S (Subset Sum) – liệt kê, đếm, tìm một nghiệm

```cpp
#include <iostream>
using namespace std;

int n = 5, S = 15, a[] = {0, 3, 34, 4, 12, 5}, x[10];
int dem = 0;
bool found = false;

// Liệt kê / đếm tất cả; cắt tỉa khi tổng vượt S (các số dương)
void Try(int i, int tong) {
    if (tong > S) return;
    if (i > n) {
        if (tong == S) { dem++; for (int j = 1; j <= n; j++) if (x[j]) cout << a[j] << " "; cout << endl; }
        return;
    }
    x[i] = 1; Try(i + 1, tong + a[i]);
    x[i] = 0; Try(i + 1, tong);
}
// Tìm một nghiệm rồi dừng
void TryMot(int i, int tong) {
    if (found || tong > S) return;
    if (tong == S) { found = true; return; }
    if (i > n) return;
    TryMot(i + 1, tong + a[i]);
    if (!found) TryMot(i + 1, tong);
}
int main() {
    Try(1, 0);
    TryMot(1, 0);
    cout << dem << " " << found << endl;
    return 0;
}
```

### Dạng 12: Chia tập thành hai phần có tổng bằng nhau (Partition)

Tương đương Subset Sum với `S = tổng / 2`. Cắt tỉa bằng **tổng hậu tố**: nếu `tong + conLai < S` thì không thể đạt.

```cpp
#include <iostream>
using namespace std;

int n = 6, a[] = {0, 3, 1, 1, 2, 2, 1}, suf[10], S;
bool found = false;

void Try(int i, int tong) {
    if (found) return;
    if (tong == S) { found = true; return; }
    if (i > n || tong > S || tong + suf[i] < S) return;       // cắt tỉa hai phía
    Try(i + 1, tong + a[i]);
    Try(i + 1, tong);
}
int main() {
    int T = 0;
    for (int i = 1; i <= n; i++) T += a[i];
    for (int i = n; i >= 1; i--) suf[i] = suf[i + 1] + a[i];
    if (T % 2 == 0) { S = T / 2; Try(1, 0); }
    cout << found << endl;                                    // 1
    return 0;
}
```

### Dạng 13: Tô màu đồ thị (m màu)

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
        if (!ok(u, c)) continue;
        color[u] = c;
        if (u == n) dem++; else Try(u + 1);
        color[u] = 0;
    }
}
int main() {
    int e[][2] = {{1,2},{2,3},{3,4},{4,1},{1,3}};
    for (auto &p : e) a[p[0]][p[1]] = a[p[1]][p[0]] = 1;
    Try(1);
    cout << dem << endl;                         // 6
    return 0;
}
```

### Dạng 14: Sudoku 9×9 (tìm một nghiệm)

Duyệt ô trống theo thứ tự, thử số 1–9, dùng mảng đánh dấu hàng/cột/khối. Dừng ngay khi tìm được.

```cpp
#include <iostream>
using namespace std;

int g[9][9];
bool hang[9][10], cot[9][10], khoi[9][10];

bool Try(int pos) {
    if (pos == 81) return true;
    int r = pos / 9, c = pos % 9;
    if (g[r][c]) return Try(pos + 1);
    int b = r / 3 * 3 + c / 3;
    for (int v = 1; v <= 9; v++) {
        if (hang[r][v] || cot[c][v] || khoi[b][v]) continue;
        g[r][c] = v; hang[r][v] = cot[c][v] = khoi[b][v] = true;
        if (Try(pos + 1)) return true;
        g[r][c] = 0; hang[r][v] = cot[c][v] = khoi[b][v] = false;
    }
    return false;
}
int main() {
    const char *s[9] = {
        "530070000", "600195000", "098000060",
        "800060003", "400803001", "700020006",
        "060000280", "000419005", "000080079"};
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++) {
            int v = s[i][j] - '0'; g[i][j] = v;
            if (v) hang[i][v] = cot[j][v] = khoi[i / 3 * 3 + j / 3][v] = true;
        }
    if (Try(0))
        for (int i = 0; i < 9; i++) { for (int j = 0; j < 9; j++) cout << g[i][j]; cout << endl; }
    return 0;
}
```

---

## A.4 Bài toán trên lưới và đồ thị

### Dạng 15: Mọi đường đi trong mê cung (từ góc trên trái đến góc dưới phải)

Đánh dấu ô đã đi, **bỏ đánh dấu khi quay lui** để các đường khác còn dùng được ô đó.

```cpp
#include <iostream>
using namespace std;

int n = 4, a[4][4] = {{1,1,0,1},{1,1,1,1},{0,1,0,1},{1,1,1,1}}, dem = 0;
bool vis[4][4];
int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};

void Try(int x, int y) {
    if (x == n - 1 && y == n - 1) { dem++; return; }
    for (int k = 0; k < 4; k++) {
        int nx = x + dx[k], ny = y + dy[k];
        if (nx < 0 || ny < 0 || nx >= n || ny >= n || !a[nx][ny] || vis[nx][ny]) continue;
        vis[nx][ny] = true;
        Try(nx, ny);
        vis[nx][ny] = false;                      // quay lui
    }
}
int main() {
    vis[0][0] = true;
    Try(0, 0);
    cout << dem << endl;
    return 0;
}
```

### Dạng 16: Mã đi tuần (Knight's Tour) trên bàn n×n

Từ một ô, đi nước mã đến ô chưa thăm sao cho thăm đủ n² ô. Quay lui thuần tuý đủ cho n = 5.

```cpp
#include <iostream>
#include <iomanip>
using namespace std;

int n = 5, b[8][8];
int dx[] = {2, 1, -1, -2, -2, -1, 1, 2}, dy[] = {1, 2, 2, 1, -1, -2, -2, -1};

bool Try(int x, int y, int buoc) {
    b[x][y] = buoc;
    if (buoc == n * n) return true;
    for (int k = 0; k < 8; k++) {
        int nx = x + dx[k], ny = y + dy[k];
        if (nx >= 0 && ny >= 0 && nx < n && ny < n && !b[nx][ny])
            if (Try(nx, ny, buoc + 1)) return true;
    }
    b[x][y] = 0;
    return false;
}
int main() {
    if (Try(0, 0, 1))
        for (int i = 0; i < n; i++) { for (int j = 0; j < n; j++) cout << setw(3) << b[i][j]; cout << endl; }
    return 0;
}
```
> Với n ≥ 6 cần heuristic **Warnsdorff** (ưu tiên ô có ít nước đi tiếp theo nhất).

### Dạng 17: Chu trình Hamilton

Cố định đỉnh 1 làm đầu; `x[i]` là đỉnh thứ i, phải kề `x[i-1]` và chưa dùng; đỉnh cuối phải kề `x[1]`.

```cpp
#include <iostream>
using namespace std;

int n = 5, a[10][10], x[10], dem = 0;
bool daDung[10];

void Try(int i) {
    for (int v = 2; v <= n; v++) {
        if (daDung[v] || !a[x[i - 1]][v]) continue;
        x[i] = v; daDung[v] = true;
        if (i == n) {
            if (a[v][1]) {
                dem++;
                for (int j = 1; j <= n; j++) cout << x[j] << " ";
                cout << "1" << endl;
            }
        } else Try(i + 1);
        daDung[v] = false;
    }
}
int main() {
    int e[][2] = {{1,2},{2,3},{3,4},{4,5},{5,1},{1,3},{2,5}};
    for (auto &p : e) a[p[0]][p[1]] = a[p[1]][p[0]] = 1;
    x[1] = 1; daDung[1] = true;
    Try(2);
    cout << dem << endl;
    return 0;
}
```

### Dạng 18: Tìm từ trong lưới ký tự (Word Search)

```cpp
#include <iostream>
#include <string>
using namespace std;

char g[3][4] = {{'A','B','C','E'}, {'S','F','C','S'}, {'A','D','E','E'}};
int R = 3, C = 4;
string w = "ABCCED";
bool vis[3][4];

bool Try(int x, int y, int k) {
    if (k == (int)w.size()) return true;
    if (x < 0 || y < 0 || x >= R || y >= C || vis[x][y] || g[x][y] != w[k]) return false;
    vis[x][y] = true;
    bool ok = Try(x + 1, y, k + 1) || Try(x - 1, y, k + 1) || Try(x, y + 1, k + 1) || Try(x, y - 1, k + 1);
    vis[x][y] = false;
    return ok;
}
int main() {
    bool ok = false;
    for (int i = 0; i < R && !ok; i++)
        for (int j = 0; j < C && !ok; j++) ok = Try(i, j, 0);
    cout << ok << endl;                    // 1
    return 0;
}
```

---

## A.5 Tối ưu bằng quay lui (chưa dùng cận)

Duyệt toàn bộ cây, cập nhật `best` tại nghiệm đầy đủ. Đúng nhưng chậm: là **điểm xuất phát** của nhánh cận (Phần B).

### Dạng 19: Cái túi 0/1 bằng quay lui thuần tuý – O(2ⁿ)

```cpp
#include <iostream>
using namespace std;

int n = 5, W = 10, w[] = {0, 5, 4, 6, 3, 2}, v[] = {0, 10, 40, 30, 50, 15}, best = 0;

void Try(int i, int tw, int tv) {
    if (i > n) { best = max(best, tv); return; }
    if (tw + w[i] <= W) Try(i + 1, tw + w[i], tv + v[i]);     // chọn (nếu còn chỗ)
    Try(i + 1, tw, tv);                                       // bỏ
}
int main() { Try(1, 0, 0); cout << best << endl; return 0; }  // 105
```

### Dạng 20: Chu trình Hamilton ngắn nhất (TSP) bằng quay lui thuần tuý – O((n-1)!)

```cpp
#include <iostream>
#include <climits>
using namespace std;

int n = 4, c[5][5] = {{0,0,0,0,0},{0,0,10,15,20},{0,10,0,35,25},{0,15,35,0,30},{0,20,25,30,0}};
int x[10], best = INT_MAX;
bool daDung[10];

void Try(int i, int cost) {
    for (int v = 2; v <= n; v++) {
        if (daDung[v]) continue;
        x[i] = v; daDung[v] = true;
        int moi = cost + c[x[i - 1]][v];
        if (i == n) best = min(best, moi + c[v][1]);
        else Try(i + 1, moi);
        daDung[v] = false;
    }
}
int main() { x[1] = 1; daDung[1] = true; Try(2, 0); cout << best << endl; return 0; }   // 80
```

---

## A.6 Các kỹ thuật cắt tỉa cho quay lui

| Kỹ thuật | Ý tưởng | Ví dụ |
|---|---|---|
| **Kiểm tra sớm** | loại giá trị sai ngay khi gán, không đợi đủ nghiệm | N-Hậu, tô màu |
| **Mảng đánh dấu O(1)** | thay vòng lặp kiểm tra O(n) bằng tra bảng | cột/chéo N-Hậu, hàng/cột/khối Sudoku |
| **Bitmask** | gộp đánh dấu vào một số nguyên | N-Hậu bitmask, TSP bitmask |
| **Sắp xếp trước** | thử ứng viên theo thứ tự có lợi, gặp vượt ngưỡng thì dừng cả vòng `for` | Subset Sum (a tăng dần: `break` thay vì `continue`) |
| **Tổng hậu tố / cận** | `tong + conLai < S` → không thể đạt | Partition |
| **Chọn biến ít lựa chọn nhất trước** (MRV) | gán ô có ít khả năng nhất | Sudoku nâng cao |
| **Phá đối xứng** | cố định phần tử đầu, chỉ xét một nửa | TSP cố định đỉnh 1, N-Hậu chỉ xét nửa cột đầu rồi nhân đôi |
| **Dừng sớm** | `if (found) return;` khi chỉ cần một nghiệm | Sudoku, Hamilton tồn tại |
| **Ghi nhớ (memo)** | trạng thái lặp lại → lưu kết quả (thành quy hoạch động) | TSP bitmask DP |

**Ví dụ phá đối xứng**: đếm nghiệm N-Hậu chỉ cần xét `x[1] ≤ n/2` rồi nhân đôi (và xử lý riêng cột giữa khi n lẻ).

---
# PHẦN B. NHÁNH CẬN (BRANCH AND BOUND)

## B.1 Khung tổng quát và các loại cận

**Nhận dạng**: bài toán **tối ưu tổ hợp** (min hoặc max) mà không gian nghiệm là cây quyết định; quay lui thuần tuý O(2ⁿ) hay O(n!) quá chậm và không có công thức quy hoạch động khả thi (n nhỏ đến vừa, thường n ≤ 20–40).

**Ý tưởng**: quay lui + **hàm cận** + **kỷ lục** (nghiệm tốt nhất đang có, `best`). Tại mỗi nút của cây, ước lượng giá trị *tốt nhất có thể đạt được* nếu đi tiếp từ nút đó; nếu ước lượng đó **không tốt hơn** kỷ lục thì **cắt cả nhánh**.

| Bài toán | Hàm cận | Điều kiện cắt | Kỷ lục khởi tạo |
|---|---|---|---|
| **Max** (cái túi, lợi nhuận) | cận **trên** (lạc quan, ≥ giá trị thật) | `canTren ≤ best` | `-∞` hoặc 0 |
| **Min** (TSP, chi phí) | cận **dưới** (lạc quan, ≤ giá trị thật) | `canDuoi ≥ best` | `+∞` |

**Khung chung**

```
void Try(int i, trạng_thái) {
    if (i == n) { best = tốt hơn(best, giá trị); return; }
    if (cận(i, trạng_thái) không tốt hơn best) return;      // CẮT TỈA
    for (mỗi lựa chọn hợp lệ v của x[i]) {
        áp dụng v;  Try(i + 1, ...);  hoàn trạng thái;
    }
}
```

**Yêu cầu của hàm cận**
1. **Hợp lệ (admissible)**: không bao giờ cắt nhầm nhánh chứa nghiệm tối ưu (max: cận trên ≥ giá trị tốt nhất thật của nhánh; min: cận dưới ≤).
2. **Chặt (tight)**: càng sát giá trị thật thì cắt càng nhiều.
3. **Rẻ**: tính nhanh (thường O(n) hoặc O(1) cập nhật dần). Cận quá chặt nhưng quá đắt có thể làm chậm hơn.

**Hai chiến lược duyệt**
- **DFS** (đệ quy, ít bộ nhớ): đơn giản, cần tìm được kỷ lục tốt sớm → *thử lựa chọn "hứa hẹn" trước*.
- **Best-first** (hàng đợi ưu tiên theo cận): luôn mở rộng nút có cận tốt nhất; tìm nghiệm tối ưu sớm hơn nhưng tốn bộ nhớ.

**Mẹo tăng hiệu quả**
- Khởi tạo `best` bằng nghiệm **tham lam** (không để `∞`).
- Sắp xếp dữ liệu để thử ứng viên tốt trước (cái túi: đơn giá giảm dần; TSP: đi cạnh ngắn trước).
- Cắt bằng `≥` / `≤` (không `>` / `<`) khi chỉ cần *một* nghiệm tối ưu.

---

## B.2 Cái túi 0/1 (Knapsack)

### Dạng 1: DFS với cận trên = nghiệm cái túi phân số (fractional knapsack)

Sắp đồ vật theo đơn giá `v/w` giảm dần. Cận trên tại nút `(i, w còn, v hiện có)` = `v` + giá trị lấp đầy phần còn lại bằng các đồ vật `i..n` theo kiểu **phân số** (cho phép lấy một phần của đồ vật cuối). Cận này hợp lệ vì nghiệm phân số luôn ≥ nghiệm 0/1.

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Do { int w, v; };
Do d[30];
int n = 5, W = 10, best = 0;

bool cmp(Do a, Do b) { return (double)a.v / a.w > (double)b.v / b.w; }

double canTren(int i, int wCon, int vHienCo) {
    double r = vHienCo;
    for (; i < n && wCon > 0; i++) {
        int lay = min(wCon, d[i].w);
        r += (double)lay * d[i].v / d[i].w;
        wCon -= lay;
    }
    return r;
}
void Try(int i, int wCon, int vHienCo) {
    best = max(best, vHienCo);                      // mọi cấu hình hợp lệ đều là nghiệm
    if (i == n) return;
    if (canTren(i, wCon, vHienCo) <= best) return;  // cắt tỉa
    if (d[i].w <= wCon) Try(i + 1, wCon - d[i].w, vHienCo + d[i].v);   // chọn (hứa hẹn hơn)
    Try(i + 1, wCon, vHienCo);                                         // bỏ
}
int main() {
    Do t[] = {{5,10},{4,40},{6,30},{3,50},{2,15}};
    for (int i = 0; i < n; i++) d[i] = t[i];
    sort(d, d + n, cmp);
    Try(0, W, 0);
    cout << best << endl;                           // 105
    return 0;
}
```

### Dạng 2: Cái túi 0/1 với in nghiệm (lưu tập đồ vật tốt nhất)

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

struct Do { int w, v, id; };
Do d[30];
int n = 5, W = 10, best = 0;
bool x[30], bestX[30];

bool cmp(Do a, Do b) { return (double)a.v / a.w > (double)b.v / b.w; }

double canTren(int i, int wCon, int v) {
    double r = v;
    for (; i < n && wCon > 0; i++) {
        int lay = min(wCon, d[i].w);
        r += (double)lay * d[i].v / d[i].w; wCon -= lay;
    }
    return r;
}
void Try(int i, int wCon, int v) {
    if (v > best) { best = v; for (int j = 0; j < n; j++) bestX[j] = x[j]; }
    if (i == n || canTren(i, wCon, v) <= best) return;
    if (d[i].w <= wCon) { x[i] = true; Try(i + 1, wCon - d[i].w, v + d[i].v); x[i] = false; }
    Try(i + 1, wCon, v);
}
int main() {
    Do t[] = {{5,10,1},{4,40,2},{6,30,3},{3,50,4},{2,15,5}};
    for (int i = 0; i < n; i++) d[i] = t[i];
    sort(d, d + n, cmp);
    Try(0, W, 0);
    cout << best << ": ";
    for (int i = 0; i < n; i++) if (bestX[i]) cout << d[i].id << " ";
    cout << endl;                                   // 105: 4 2 5 (đồ vật 2, 4, 5)
    return 0;
}
```

---

## B.3 Bài toán người du lịch (TSP)

**Mô hình**: cố định đỉnh xuất phát 1; `x[i]` là thành phố thứ i; chi phí `c[u][v]`. Cần chu trình qua mọi thành phố đúng một lần với tổng chi phí nhỏ nhất.

### Dạng 1: Cận dưới đơn giản = chi phí hiện tại + (số cạnh còn lại) × (cạnh nhỏ nhất)

```cpp
#include <iostream>
#include <climits>
using namespace std;

int n = 4, c[5][5] = {{0,0,0,0,0},{0,0,10,15,20},{0,10,0,35,25},{0,15,35,0,30},{0,20,25,30,0}};
int x[10], best = INT_MAX, cmin = INT_MAX;
bool daDung[10];

void Try(int i, int cost) {
    // đã đi i-1 thành phố (i-2 cạnh); còn n-(i-2) cạnh gồm cả cạnh quay về
    if (cost + (n - i + 2) * cmin >= best) return;
    for (int v = 2; v <= n; v++) {
        if (daDung[v]) continue;
        x[i] = v; daDung[v] = true;
        int moi = cost + c[x[i - 1]][v];
        if (i == n) best = min(best, moi + c[v][1]);
        else Try(i + 1, moi);
        daDung[v] = false;
    }
}
int main() {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) if (i != j) cmin = min(cmin, c[i][j]);
    x[1] = 1; daDung[1] = true;
    Try(2, 0);
    cout << best << endl;                           // 80
    return 0;
}
```

### Dạng 2: Cận dưới chặt hơn – tổng cạnh ra nhỏ nhất của các đỉnh chưa thăm

Mỗi đỉnh còn lại (và đỉnh hiện tại) phải có một cạnh đi ra → chi phí thêm ≥ tổng `minOut[u]` của các đỉnh chưa thăm cộng cạnh ra nhỏ nhất của đỉnh hiện tại.

```cpp
#include <iostream>
#include <climits>
using namespace std;

int n = 5;
int c[6][6] = {
    {0, 0,  0,  0,  0,  0},
    {0, 0, 14,  4, 10, 20},
    {0, 14, 0,  7,  8,  7},
    {0, 4,  5,  0,  7, 16},
    {0, 11, 7,  9,  0,  2},
    {0, 18, 7, 17,  4,  0}};
int x[10], best = INT_MAX, minOut[10];
bool daDung[10];

void Try(int i, int cost, int tongMinConLai) {
    int u = x[i - 1];
    if (cost + minOut[u] + tongMinConLai >= best) return;       // cận dưới
    for (int v = 2; v <= n; v++) {
        if (daDung[v]) continue;
        x[i] = v; daDung[v] = true;
        int moi = cost + c[u][v];
        if (i == n) best = min(best, moi + c[v][1]);
        else Try(i + 1, moi, tongMinConLai - minOut[v]);
        daDung[v] = false;
    }
}
int main() {
    int tong = 0;
    for (int i = 1; i <= n; i++) {
        minOut[i] = INT_MAX;
        for (int j = 1; j <= n; j++) if (i != j) minOut[i] = min(minOut[i], c[i][j]);
    }
    for (int i = 2; i <= n; i++) tong += minOut[i];
    x[1] = 1; daDung[1] = true;
    Try(2, 0, tong);                       // tong = tổng minOut của mọi đỉnh chưa thăm (2..n)
    cout << best << endl;
    return 0;
}
```
> Lưu ý khi gọi `Try`: `tongMinConLai` là tổng `minOut` của các đỉnh **chưa thăm** (lúc đầu là 2..n); khi thăm `v` thì trừ `minOut[v]`. Cận dưới = chi phí hiện tại + cạnh ra nhỏ nhất của đỉnh đang đứng + tổng `minOut` các đỉnh chưa thăm.

### Dạng 3: Sắp thứ tự duyệt – đi đỉnh gần nhất trước

Thay vòng `for v = 2..n` bằng duyệt các đỉnh chưa thăm theo thứ tự `c[u][v]` tăng dần để tìm kỷ lục tốt sớm.

```cpp
#include <iostream>
#include <climits>
#include <algorithm>
#include <vector>
using namespace std;

int n = 4, c[5][5] = {{0,0,0,0,0},{0,0,10,15,20},{0,10,0,35,25},{0,15,35,0,30},{0,20,25,30,0}};
int best = INT_MAX, cmin = INT_MAX;
bool daDung[10];

void Try(int u, int dem, int cost) {
    if (dem == n) { best = min(best, cost + c[u][1]); return; }
    if (cost + (n - dem + 1) * cmin >= best) return;
    vector<int> ds;
    for (int v = 2; v <= n; v++) if (!daDung[v]) ds.push_back(v);
    sort(ds.begin(), ds.end(), [&](int a, int b) { return c[u][a] < c[u][b]; });
    for (int v : ds) {
        daDung[v] = true;
        Try(v, dem + 1, cost + c[u][v]);
        daDung[v] = false;
    }
}
int main() {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) if (i != j) cmin = min(cmin, c[i][j]);
    daDung[1] = true;
    Try(1, 1, 0);
    cout << best << endl;                           // 80
    return 0;
}
```

---

## B.4 Bài toán phân công (Assignment)

**Mô hình**: n người, n công việc, `c[i][j]` = chi phí người i làm việc j. Mỗi người một việc, mỗi việc một người; tổng chi phí nhỏ nhất.

**Cận dưới**: chi phí hiện tại + tổng, với mỗi người chưa phân công, của chi phí nhỏ nhất trong các việc **còn trống**.

```cpp
#include <iostream>
#include <climits>
using namespace std;

int n = 4, c[5][5] = {
    {0, 0,  0,  0,  0},
    {0, 9,  2,  7,  8},
    {0, 6,  4,  3,  7},
    {0, 5,  8,  1,  8},
    {0, 7,  6,  9,  4}};
int best = INT_MAX;
bool viecDung[10];

int canDuoi(int i, int cost) {                    // người i..n chưa phân công
    int r = cost;
    for (int p = i; p <= n; p++) {
        int mn = INT_MAX;
        for (int j = 1; j <= n; j++) if (!viecDung[j]) mn = min(mn, c[p][j]);
        r += mn;
    }
    return r;
}
void Try(int i, int cost) {
    if (i > n) { best = min(best, cost); return; }
    if (canDuoi(i, cost) >= best) return;
    for (int j = 1; j <= n; j++) {
        if (viecDung[j]) continue;
        viecDung[j] = true;
        Try(i + 1, cost + c[i][j]);
        viecDung[j] = false;
    }
}
int main() { Try(1, 0); cout << best << endl; return 0; }   // 13
```
> Bài toán phân công có thuật toán chính xác O(n³) (thuật toán Hungary); nhánh cận dùng để minh hoạ kỹ thuật và khi có ràng buộc phụ.

---

## B.5 Tô màu đồ thị với số màu tối thiểu

**Mô hình**: gán màu cho các đỉnh sao cho hai đỉnh kề khác màu, dùng ít màu nhất (sắc số).

**Cận**: nếu số màu đã dùng `≥ best` thì cắt (cận dưới của nhánh = số màu đang dùng). Với đỉnh `u`, chỉ thử các màu `1..min(đang dùng + 1, best - 1)` (màu mới chỉ mở theo thứ tự → **phá đối xứng**).

```cpp
#include <iostream>
using namespace std;

int n = 5, a[10][10], color[10], best;

bool ok(int u, int c) {
    for (int v = 1; v <= n; v++) if (a[u][v] && color[v] == c) return false;
    return true;
}
void Try(int u, int dungMau) {
    if (u > n) { best = min(best, dungMau); return; }
    for (int c = 1; c <= min(dungMau + 1, best - 1); c++) {      // cắt: không dùng ≥ best màu
        if (!ok(u, c)) continue;
        color[u] = c;
        Try(u + 1, max(dungMau, c));
        color[u] = 0;
    }
}
int main() {
    int e[][2] = {{1,2},{1,3},{2,3},{3,4},{4,5},{3,5}};
    for (auto &p : e) a[p[0]][p[1]] = a[p[1]][p[0]] = 1;
    best = n;                                      // cận ban đầu: mỗi đỉnh một màu
    color[1] = 1;
    Try(2, 1);
    cout << best << endl;                          // 3
    return 0;
}
```

---

## B.6 Đóng thùng (Bin Packing)

**Mô hình**: n món đồ kích thước `s[i]`, thùng dung lượng `C`; dùng ít thùng nhất.

**Cận dưới toàn cục**: `⌈tổng / C⌉`. Nếu tìm được nghiệm bằng cận này → dừng ngay. Sắp món **giảm dần** để xếp món to trước (First-Fit Decreasing cho `best` ban đầu).

```cpp
#include <iostream>
#include <algorithm>
#include <functional>
using namespace std;

int n = 8, C = 10, s[] = {5, 7, 5, 2, 4, 2, 5, 1}, thung[20], best, canDuoiToanCuc;

void Try(int i, int soThung) {
    if (best == canDuoiToanCuc) return;            // đã chạm cận dưới → tối ưu
    if (soThung >= best) return;                   // cắt tỉa
    if (i == n) { best = soThung; return; }
    for (int t = 0; t < soThung; t++) {            // xếp vào thùng đã mở
        if (thung[t] + s[i] <= C) {
            thung[t] += s[i];
            Try(i + 1, soThung);
            thung[t] -= s[i];
        }
    }
    thung[soThung] = s[i];                         // mở thùng mới
    Try(i + 1, soThung + 1);
    thung[soThung] = 0;
}
int main() {
    sort(s, s + n, greater<int>());
    int tong = 0; for (int i = 0; i < n; i++) tong += s[i];
    canDuoiToanCuc = (tong + C - 1) / C;
    // nghiệm ban đầu: First-Fit Decreasing
    int ff[20] = {0}, m = 0;
    for (int i = 0; i < n; i++) {
        int t = 0;
        while (t < m && ff[t] + s[i] > C) t++;
        if (t == m) m++;
        ff[t] += s[i];
    }
    best = m + 1;                                  // +1 để Try vẫn tìm được nghiệm bằng FFD
    Try(0, 0);
    cout << best << endl;                          // 4 (tổng 31 → cận dưới 4)
    return 0;
}
```

---

## B.7 Đường đi ngắn nhất trên lưới bằng DFS + cận

**Mô hình**: tìm đường từ `(0,0)` đến `(n-1,n-1)` ít bước nhất, ô `0` là tường.

**Cận dưới**: `độ dài hiện tại + khoảng cách Manhattan đến đích` (không thể ngắn hơn). Cắt nếu `≥ best`. Thêm `dist[x][y]` tốt nhất đã đến ô để không đi lại vòng.

```cpp
#include <iostream>
#include <cstdlib>
#include <climits>
using namespace std;

int n = 5, a[5][5] = {
    {1,1,1,0,1},
    {0,0,1,0,1},
    {1,1,1,1,1},
    {1,0,0,0,1},
    {1,1,1,1,1}};
int best = INT_MAX, dist[5][5];
int dx[] = {1, 0, -1, 0}, dy[] = {0, 1, 0, -1};

void Try(int x, int y, int len) {
    if (len + abs(n - 1 - x) + abs(n - 1 - y) >= best) return;    // cận dưới
    if (dist[x][y] <= len) return;                                 // đã có cách đến ô này ngắn hơn
    dist[x][y] = len;
    if (x == n - 1 && y == n - 1) { best = len; return; }
    for (int k = 0; k < 4; k++) {
        int nx = x + dx[k], ny = y + dy[k];
        if (nx >= 0 && ny >= 0 && nx < n && ny < n && a[nx][ny]) Try(nx, ny, len + 1);
    }
}
int main() {
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) dist[i][j] = INT_MAX;
    Try(0, 0, 0);
    cout << best << endl;                          // 8
    return 0;
}
```
> Trên lưới không trọng số, BFS là O(n²) và nên dùng; ví dụ này minh hoạ cận Manhattan (cùng ý tưởng với A*).

---

## B.8 Nhánh cận duyệt theo best-first (hàng đợi ưu tiên)

Mỗi nút trong hàng đợi lưu `(cận, tầng, trạng thái)`. Luôn lấy nút có **cận tốt nhất** (cận trên lớn nhất cho bài max). Nút đầu tiên lấy ra là **nút lá** → chính là nghiệm tối ưu (vì mọi nút còn lại có cận không tốt hơn).

### Dạng: Cái túi 0/1 best-first

```cpp
#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

struct Do { int w, v; };
Do d[30];
int n = 5, W = 10;

struct Node {
    int i, w, v;          // đã xét i đồ vật, trọng lượng w, giá trị v
    double bound;
    bool operator<(const Node &o) const { return bound < o.bound; }   // priority_queue: bound lớn nhất ở đỉnh
};
bool cmp(Do a, Do b) { return (double)a.v / a.w > (double)b.v / b.w; }

double canTren(int i, int w, int v) {
    if (w > W) return -1;
    double r = v; int wCon = W - w;
    for (; i < n && wCon > 0; i++) {
        int lay = min(wCon, d[i].w);
        r += (double)lay * d[i].v / d[i].w; wCon -= lay;
    }
    return r;
}
int main() {
    Do t[] = {{5,10},{4,40},{6,30},{3,50},{2,15}};
    for (int i = 0; i < n; i++) d[i] = t[i];
    sort(d, d + n, cmp);

    priority_queue<Node> pq;
    int best = 0;
    pq.push({0, 0, 0, canTren(0, 0, 0)});
    while (!pq.empty()) {
        Node u = pq.top(); pq.pop();
        if (u.bound <= best) continue;             // cận không vượt kỷ lục → bỏ
        if (u.i == n) continue;
        // Chọn đồ vật i
        Node a = {u.i + 1, u.w + d[u.i].w, u.v + d[u.i].v, 0};
        if (a.w <= W) {
            best = max(best, a.v);
            a.bound = canTren(a.i, a.w, a.v);
            if (a.bound > best) pq.push(a);
        }
        // Bỏ đồ vật i
        Node b = {u.i + 1, u.w, u.v, canTren(u.i + 1, u.w, u.v)};
        if (b.bound > best) pq.push(b);
    }
    cout << best << endl;                          // 105
    return 0;
}
```

---

# PHẦN C. SO SÁNH, NHẬN DẠNG ĐỀ, LỖI HAY MẮC

## C.1 Quay lui và nhánh cận

| Tiêu chí | Quay lui | Nhánh cận |
|---|---|---|
| Mục tiêu | liệt kê, đếm, tìm nghiệm thoả ràng buộc | tìm nghiệm **tối ưu** |
| Cắt tỉa dựa vào | **ràng buộc** (nghiệm không hợp lệ) | ràng buộc **và** hàm cận (nghiệm không thể tốt hơn kỷ lục) |
| Cần hàm đánh giá | không | có (cận trên/dưới) |
| Biến cần thêm | — | `best` (kỷ lục), hàm cận |
| Duyệt | DFS | DFS hoặc best-first |
| Độ phức tạp xấu nhất | mũ | mũ (vẫn có thể rất chậm nếu cận yếu) |
| Ví dụ | N-Hậu, Sudoku, hoán vị, tô màu | cái túi 0/1, TSP, phân công, bin packing |

## C.2 Bảng nhận dạng đề bài

| Dấu hiệu | Dùng |
|---|---|
| "Liệt kê tất cả…", "có bao nhiêu cách…", n ≤ 20 | Quay lui (hoặc sinh) |
| "Có tồn tại cách… hay không?" | Quay lui + cờ `found` |
| Lưới / đồ thị, "mọi đường đi", "đi qua mỗi ô một lần" | Quay lui có đánh dấu `vis` + bỏ đánh dấu |
| Ràng buộc cứng (N-Hậu, Sudoku, tô màu) | Quay lui + mảng đánh dấu |
| "Tìm … lớn nhất/nhỏ nhất", n ≤ 20–40, không có QHĐ | Nhánh cận |
| Cái túi, giá trị/trọng lượng lớn nên QHĐ không dùng được | Nhánh cận (cận trên phân số) |
| TSP, n ≤ 15–20 | Nhánh cận (hoặc bitmask DP O(2ⁿ·n²) khi n ≤ 20) |
| Có công thức truy hồi, trạng thái lặp | **Quy hoạch động** (ưu tiên hơn) |
| Chọn tham lam chứng minh được | **Tham lam** (ưu tiên hơn) |

## C.3 Lỗi sinh viên hay mắc

1. **Quên hoàn trạng thái** sau lời gọi đệ quy (`daDung[v] = false`, `vis[x][y] = false`, trừ lại tổng).
2. Hoàn trạng thái **cả khi chưa gán** (hoặc không hoàn khi `return` sớm giữa chừng).
3. `cnt++` / `dem++` đặt sai chỗ (mọi lời gọi thay vì chỉ ở nghiệm đầy đủ); quên reset `dem`, `best` giữa các test.
4. Điều kiện dừng sai: `i == n` hay `i > n` tuỳ cách đánh số (0-based vs 1-based).
5. Lệch chỉ số khi khai báo ma trận chi phí: dữ liệu viết từ 0 nhưng duyệt từ 1.
6. Kiểm tra ràng buộc bằng vòng lặp O(n) ở mỗi bước thay vì mảng đánh dấu O(1).
7. **Hàm cận không hợp lệ** (max: cận "trên" thực ra thấp hơn giá trị thật) → cắt nhầm, ra kết quả sai nhưng chạy nhanh. Luôn kiểm tra với dữ liệu nhỏ bằng quay lui thuần tuý.
8. Dùng `>`/`<` thay vì `>=`/`<=` khi cắt (không sai nhưng cắt kém); hoặc ngược lại cắt `>=` khi cần liệt kê **mọi** nghiệm tối ưu.
9. `best` khởi tạo sai (max: `0` chỉ đúng khi giá trị không âm; min: dùng `INT_MAX` rồi cộng → tràn số).
10. Cái túi nhánh cận: **quên sắp xếp theo đơn giá** trước khi tính cận phân số → cận sai.
11. Không thử ứng viên tốt trước → kỷ lục đến muộn, cắt tỉa gần như không hiệu quả.
12. Tìm một nghiệm nhưng quên dừng toàn bộ đệ quy sau khi `found = true` (chỉ `return` một tầng).
13. Truyền mảng lớn **theo giá trị** trong `Try` (vector/string) → chậm và tốn bộ nhớ.
14. Cho rằng nhánh cận luôn nhanh: với cận yếu, độ phức tạp vẫn mũ; khi `n` lớn cần heuristic hoặc QHĐ.

---

## Tài liệu tham khảo

- Nguyễn Duy Phương, Nguyễn Mạnh Sơn. *Bài giảng Cấu trúc dữ liệu và giải thuật*, mục 2.3 (Quay lui) và 2.6 (Nhánh cận). Học viện Công nghệ Bưu chính Viễn thông, 2020.
- Cormen, Leiserson, Rivest, Stein. *Introduction to Algorithms*.
- Levitin. *Introduction to the Design and Analysis of Algorithms* (chương Backtracking & Branch-and-Bound).
