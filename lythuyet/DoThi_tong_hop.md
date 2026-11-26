# TỔNG HỢP CÁC DẠNG BÀI THUẬT TOÁN ĐỒ THỊ (GRAPH) – C++

> Mỗi dạng gồm: **nhận dạng → ý tưởng → độ phức tạp → code mẫu C++ hoàn chỉnh**.
> Code viết theo phong cách C-style (mảng/vector toàn cục), mỗi đoạn là một chương trình độc lập, đã biên dịch thử với `g++ -std=c++17`. Đỉnh đánh số từ 1 (trừ khi ghi chú khác).

## Mục lục

1. [Khái niệm và biểu diễn đồ thị](#1-khái-niệm-và-biểu-diễn-đồ-thị)
2. [Duyệt đồ thị: DFS, BFS và các bài kinh điển](#2-duyệt-đồ-thị)
3. [Kiểm tra tính chất: chu trình, hai phía, cây](#3-kiểm-tra-tính-chất)
4. [Liên thông: thành phần liên thông mạnh, cầu, khớp](#4-tính-liên-thông-nâng-cao)
5. [Sắp xếp topo và QHĐ trên DAG](#5-sắp-xếp-topo-và-qhđ-trên-dag)
6. [Đồ thị Euler](#6-đồ-thị-euler)
7. [Đồ thị Hamilton](#7-đồ-thị-hamilton)
8. [Cây khung nhỏ nhất và DSU](#8-cây-khung-nhỏ-nhất-và-dsu)
9. [Đường đi ngắn nhất](#9-đường-đi-ngắn-nhất)
10. [Luồng cực đại và ghép cặp](#10-luồng-cực-đại-và-ghép-cặp)
11. [Bài toán trên cây: đường kính, LCA](#11-bài-toán-trên-cây)
12. [Bảng nhận dạng đề bài](#12-bảng-nhận-dạng-đề-bài)
13. [Lỗi sinh viên hay mắc](#13-lỗi-sinh-viên-hay-mắc)

---

# 1. KHÁI NIỆM VÀ BIỂU DIỄN ĐỒ THỊ

## 1.1 Thuật ngữ nhanh

| Thuật ngữ | Ý nghĩa |
|---|---|
| Vô hướng / có hướng | cạnh `(u,v)` hai chiều / một chiều `u → v` |
| Bậc `deg(u)` | số cạnh kề `u` (có hướng: bậc vào `in`, bậc ra `out`) |
| Đường đi / chu trình | dãy đỉnh kề nhau liên tiếp / đường đi khép kín |
| Liên thông | mọi cặp đỉnh có đường đi (có hướng: *liên thông mạnh* / *yếu*) |
| Cây | đồ thị vô hướng, liên thông, không chu trình (n đỉnh, n − 1 cạnh) |
| DAG | đồ thị có hướng không chu trình |
| Hai phía | tô được hai màu sao cho mọi cạnh nối hai màu khác nhau |
| Tổng bậc | `Σ deg(u) = 2 · số cạnh` (vô hướng) |

## 1.2 Ba cách biểu diễn

| Cách | Bộ nhớ | Kiểm tra cạnh (u,v) | Duyệt kề của u | Khi nào dùng |
|---|---|---|---|---|
| Ma trận kề | O(V²) | O(1) | O(V) | V ≤ ~2000, đồ thị dày, Floyd |
| Danh sách cạnh | O(E) | O(E) | O(E) | Kruskal, Bellman-Ford |
| Danh sách kề | O(V + E) | O(deg) | O(deg) | **mặc định** (DFS, BFS, Dijkstra, Prim) |

### Mẫu: đọc đồ thị và dựng cả ba cách (vô hướng, có trọng số)

```cpp
#include <iostream>
#include <vector>
using namespace std;

int n = 5, m = 5;
int a[10][10];                                   // ma trận kề (0 = không có cạnh)
vector<pair<int,int>> ke[10];                    // danh sách kề: (đỉnh kề, trọng số)
struct Canh { int u, v, w; };
vector<Canh> dsCanh;                             // danh sách cạnh

int main() {
    int e[][3] = {{1,2,4},{1,3,1},{2,4,2},{3,4,5},{4,5,3}};
    for (auto &c : e) {
        int u = c[0], v = c[1], w = c[2];
        a[u][v] = a[v][u] = w;                   // vô hướng: ghi hai chiều
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});                 // có hướng: bỏ dòng này
        dsCanh.push_back({u, v, w});
    }
    for (int u = 1; u <= n; u++) {
        cout << u << ":";
        for (auto [v, w] : ke[u]) cout << " " << v << "(" << w << ")";
        cout << endl;
    }
    return 0;
}
```

### Mẫu: tính bậc, kiểm tra đồ thị đầy đủ / đều, đếm đường đi độ dài k bằng luỹ thừa ma trận kề

`(A^k)[i][j]` = số đường đi (có thể lặp đỉnh/cạnh) độ dài đúng `k` từ i đến j.

```cpp
#include <iostream>
using namespace std;
typedef long long ll;

const int N = 3;
struct MT { ll a[N][N]; };

MT nhan(MT x, MT y) {
    MT r; for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) r.a[i][j] = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            for (int k = 0; k < N; k++) r.a[i][j] += x.a[i][k] * y.a[k][j];
    return r;
}
int main() {
    MT A = {{{0,1,1},{1,0,1},{1,1,0}}};          // tam giác 3 đỉnh
    for (int i = 0; i < N; i++) {
        int deg = 0; for (int j = 0; j < N; j++) deg += A.a[i][j];
        cout << "deg(" << i + 1 << ") = " << deg << endl;
    }
    MT P = nhan(A, A);                           // A^2 (luỹ thừa nhanh: bình phương liên tục)
    cout << P.a[0][0] << " " << P.a[0][1] << endl;   // 2 1
    return 0;
}
```

---

# 2. DUYỆT ĐỒ THỊ

| Thuật toán | Cấu trúc | Độ phức tạp | Dùng cho |
|---|---|---|---|
| **DFS** | đệ quy / stack | O(V + E) | thành phần liên thông, chu trình, topo, cầu/khớp, SCC |
| **BFS** | queue | O(V + E) | **đường đi ngắn nhất (không trọng số)**, tầng, mê cung |

## Dạng 2.1: DFS, BFS cơ bản và truy vết đường đi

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
    queue<int> q; q.push(s); daTham[s] = true;      // đánh dấu NGAY khi đẩy vào queue
    while (!q.empty()) {
        int u = q.front(); q.pop();
        cout << u << " ";
        for (int v : ke[u]) if (!daTham[v]) { daTham[v] = true; cha[v] = u; q.push(v); }
    }
}
void duongDi(int s, int t) {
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
    dfs(1); cout << endl;                            // 1 2 4 5 3 6 7
    bfs(1); cout << endl;                            // 1 2 3 4 5 6 7
    duongDi(1, 7); cout << endl;                     // 1 3 7
    return 0;
}
```

## Dạng 2.2: DFS không đệ quy (dùng stack, tránh tràn stack khi V ~ 10⁶)

```cpp
#include <iostream>
#include <vector>
#include <stack>
using namespace std;

vector<int> ke[10];
bool daTham[10];

int main() {
    int e[][2] = {{1,2},{1,3},{2,4},{2,5},{3,6},{3,7}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); ke[c[1]].push_back(c[0]); }
    stack<int> st; st.push(1);
    while (!st.empty()) {
        int u = st.top(); st.pop();
        if (daTham[u]) continue;
        daTham[u] = true;
        cout << u << " ";
        for (int i = (int)ke[u].size() - 1; i >= 0; i--)      // đẩy ngược để giữ thứ tự như DFS đệ quy
            if (!daTham[ke[u][i]]) st.push(ke[u][i]);
    }
    cout << endl;                                              // 1 2 4 5 3 6 7
    return 0;
}
```

## Dạng 2.3: Đếm thành phần liên thông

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
    cout << dem << endl;                             // 3
    return 0;
}
```

## Dạng 2.4: Loang trên lưới (Flood Fill) – đếm "hòn đảo"

Lưới coi như đồ thị ẩn: mỗi ô nối với 4 ô kề.

```cpp
#include <iostream>
using namespace std;

int n = 4, m = 5;
char g[4][6] = {"11000", "11000", "00100", "00011"};
int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};

void loang(int x, int y) {
    g[x][y] = '0';
    for (int k = 0; k < 4; k++) {
        int nx = x + dx[k], ny = y + dy[k];
        if (nx >= 0 && ny >= 0 && nx < n && ny < m && g[nx][ny] == '1') loang(nx, ny);
    }
}
int main() {
    int dem = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) if (g[i][j] == '1') { dem++; loang(i, j); }
    cout << dem << endl;                             // 3
    return 0;
}
```

## Dạng 2.5: BFS đường ngắn nhất trên lưới (có tường, truy vết)

```cpp
#include <iostream>
#include <queue>
#include <cstring>
#include <algorithm>
#include <string>
using namespace std;

int main() {
    char g[5][6] = {"S.#..", "..#.#", "....#", ".##..", "...E."};
    int n = 5, m = 5, d[5][5];
    memset(d, -1, sizeof(d));
    pair<int,int> cha[5][5];
    int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
    queue<pair<int,int>> q;
    q.push({0, 0}); d[0][0] = 0;
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx >= 0 && ny >= 0 && nx < n && ny < m && g[nx][ny] != '#' && d[nx][ny] == -1) {
                d[nx][ny] = d[x][y] + 1; cha[nx][ny] = {x, y};
                q.push({nx, ny});
            }
        }
    }
    cout << d[4][3] << endl;                         // 7
    for (auto p = make_pair(4, 3); p != make_pair(0, 0); p = cha[p.first][p.second])
        cout << "(" << p.first << "," << p.second << ") ";
    cout << "(0,0)" << endl;
    return 0;
}
```

## Dạng 2.6: BFS đa nguồn (khoảng cách tới nguồn gần nhất)

Đẩy **tất cả nguồn** vào queue với khoảng cách 0.

```cpp
#include <iostream>
#include <queue>
#include <cstring>
using namespace std;

int main() {
    int n = 3, m = 3, d[3][3];
    memset(d, -1, sizeof(d));
    queue<pair<int,int>> q;
    q.push({0, 0}); d[0][0] = 0;
    q.push({2, 2}); d[2][2] = 0;
    int dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx >= 0 && ny >= 0 && nx < n && ny < m && d[nx][ny] == -1) {
                d[nx][ny] = d[x][y] + 1; q.push({nx, ny});
            }
        }
    }
    for (int i = 0; i < n; i++) { for (int j = 0; j < m; j++) cout << d[i][j] << " "; cout << endl; }
    return 0;                                         // 0 1 2 / 1 2 1 / 2 1 0
}
```

## Dạng 2.7: BFS 0–1 (trọng số chỉ 0 hoặc 1) bằng deque – O(V + E)

Cạnh trọng số 0 → `push_front`; cạnh trọng số 1 → `push_back`.

```cpp
#include <iostream>
#include <deque>
#include <vector>
using namespace std;

vector<pair<int,int>> ke[10];

int main() {
    int n = 4;
    int e[][3] = {{1,2,0},{2,3,1},{1,3,1},{3,4,0}};
    for (auto &c : e) { ke[c[0]].push_back({c[1], c[2]}); ke[c[1]].push_back({c[0], c[2]}); }
    vector<int> d(n + 1, 1e9);
    deque<int> dq; d[1] = 0; dq.push_back(1);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        for (auto [v, w] : ke[u])
            if (d[u] + w < d[v]) {
                d[v] = d[u] + w;
                if (w == 0) dq.push_front(v); else dq.push_back(v);
            }
    }
    for (int u = 1; u <= n; u++) cout << d[u] << " ";     // 0 0 1 1
    cout << endl;
    return 0;
}
```

---

# 3. KIỂM TRA TÍNH CHẤT

## Dạng 3.1: Phát hiện chu trình

- **Vô hướng**: gặp đỉnh đã thăm **không phải cha** → có chu trình (hoặc dùng DSU: cạnh nối hai đỉnh cùng tập).
- **Có hướng**: ba màu (0 chưa thăm, 1 đang thăm, 2 xong); gặp đỉnh màu 1 (cạnh ngược) → có chu trình.

```cpp
#include <iostream>
#include <vector>
using namespace std;

vector<int> ke[10], kh[10];
bool visited[10];
int mau[10];

bool chuTrinhVoHuong(int u, int cha) {
    visited[u] = true;
    for (int v : ke[u]) {
        if (!visited[v]) { if (chuTrinhVoHuong(v, u)) return true; }
        else if (v != cha) return true;
    }
    return false;
}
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
    for (auto &c : e) {
        ke[c[0]].push_back(c[1]); ke[c[1]].push_back(c[0]);
        kh[c[0]].push_back(c[1]);
    }
    cout << chuTrinhVoHuong(1, 0) << " " << chuTrinhCoHuong(1) << endl;   // 1 1
    return 0;
}
```
> Lưu ý: với đa đồ thị (có cạnh song song) cần so sánh **id cạnh** chứ không so sánh đỉnh cha.

## Dạng 3.2: Đồ thị hai phía (tô hai màu bằng BFS)

Đồ thị hai phía ⇔ **không có chu trình độ dài lẻ**.

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int n = 4;
vector<int> ke[10];
int mau[10];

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
    bool ok = true;
    for (int u = 1; u <= n && ok; u++) if (!mau[u]) ok = haiPhia(u);    // nhiều thành phần liên thông
    cout << ok << endl;                                                  // 1
    return 0;
}
```

## Dạng 3.3: Kiểm tra một đồ thị có phải là cây

Cây ⇔ **liên thông** và **số cạnh = V − 1**.

```cpp
#include <iostream>
#include <vector>
using namespace std;

vector<int> ke[10];
bool daTham[10];
void dfs(int u) { daTham[u] = true; for (int v : ke[u]) if (!daTham[v]) dfs(v); }

int main() {
    int n = 5, m = 4;
    int e[][2] = {{1,2},{1,3},{2,4},{2,5}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); ke[c[1]].push_back(c[0]); }
    dfs(1);
    int dem = 0; for (int u = 1; u <= n; u++) dem += daTham[u];
    cout << (m == n - 1 && dem == n) << endl;        // 1
    return 0;
}
```

---

# 4. TÍNH LIÊN THÔNG NÂNG CAO

## Dạng 4.1: Thành phần liên thông mạnh (SCC) – Kosaraju, O(V + E)

1. DFS trên đồ thị gốc, ghi thứ tự **kết thúc**.
2. DFS trên đồ thị **đảo chiều** theo thứ tự kết thúc **giảm dần**; mỗi cây DFS là một SCC.

```cpp
#include <iostream>
#include <vector>
using namespace std;

int n = 8, comp[10], soComp = 0;
vector<int> ke[10], dao[10], thuTu;
bool vis[10];

void dfs1(int u) { vis[u] = true; for (int v : ke[u]) if (!vis[v]) dfs1(v); thuTu.push_back(u); }
void dfs2(int u) { comp[u] = soComp; for (int v : dao[u]) if (!comp[v]) dfs2(v); }

int main() {
    int e[][2] = {{1,2},{2,3},{3,1},{3,4},{4,5},{5,6},{6,4},{7,6},{7,8},{8,7}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); dao[c[1]].push_back(c[0]); }
    for (int u = 1; u <= n; u++) if (!vis[u]) dfs1(u);
    for (int i = (int)thuTu.size() - 1; i >= 0; i--)
        if (!comp[thuTu[i]]) { soComp++; dfs2(thuTu[i]); }
    cout << soComp << endl;                          // 3
    for (int u = 1; u <= n; u++) cout << comp[u] << " ";
    cout << endl;
    return 0;
}
```
> Rút gọn mỗi SCC thành một đỉnh → **đồ thị ngưng tụ (condensation)** là một DAG.

## Dạng 4.2: Cầu và khớp (Tarjan low-link), O(V + E)

- `tin[u]`: thời điểm vào; `low[u]`: thời điểm vào nhỏ nhất có thể tới được từ cây con của `u` bằng tối đa một cạnh ngược.
- Cạnh `(u,v)` (v là con) là **cầu** nếu `low[v] > tin[u]`.
- `u` là **khớp** nếu (u không phải gốc và có con `v` với `low[v] ≥ tin[u]`) hoặc (u là gốc và có ≥ 2 con).

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n = 5, timer_ = 0, tin[10], low[10];
vector<pair<int,int>> ke[10];                        // (đỉnh kề, id cạnh)
vector<pair<int,int>> cau;
bool khop[10];

void dfs(int u, int canhCha) {
    tin[u] = low[u] = ++timer_;
    int con = 0;
    for (auto [v, id] : ke[u]) {
        if (id == canhCha) continue;
        if (tin[v]) low[u] = min(low[u], tin[v]);    // cạnh ngược
        else {
            dfs(v, id); con++;
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) cau.push_back({u, v});
            if (canhCha != -1 && low[v] >= tin[u]) khop[u] = true;
        }
    }
    if (canhCha == -1 && con > 1) khop[u] = true;
}
int main() {
    int e[][2] = {{1,2},{1,3},{2,3},{1,4},{4,5}};
    for (int i = 0; i < 5; i++) {
        ke[e[i][0]].push_back({e[i][1], i});
        ke[e[i][1]].push_back({e[i][0], i});
    }
    dfs(1, -1);
    for (auto &c : cau) cout << "Cau: " << c.first << "-" << c.second << endl;    // 4-5, 1-4
    for (int u = 1; u <= n; u++) if (khop[u]) cout << "Khop: " << u << endl;      // 1, 4
    return 0;
}
```

---

# 5. SẮP XẾP TOPO VÀ QHĐ TRÊN DAG

**Sắp xếp topo**: thứ tự các đỉnh sao cho mọi cạnh `u → v` có `u` đứng trước `v`. Tồn tại ⇔ đồ thị là **DAG**.

## Dạng 5.1: Kahn (BFS theo bậc vào) – phát hiện chu trình, thứ tự từ điển nhỏ nhất

Dùng `priority_queue` min-heap để lấy **thứ tự topo từ điển nhỏ nhất**.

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
    priority_queue<int, vector<int>, greater<int>> pq;       // thay bằng queue nếu không cần từ điển
    for (int u = 0; u < n; u++) if (!vao[u]) pq.push(u);
    vector<int> kq;
    while (!pq.empty()) {
        int u = pq.top(); pq.pop(); kq.push_back(u);
        for (int v : ke[u]) if (--vao[v] == 0) pq.push(v);
    }
    if ((int)kq.size() < n) cout << "Co chu trinh";
    else for (int x : kq) cout << x << " ";                  // 4 5 0 2 3 1
    cout << endl;
    return 0;
}
```

## Dạng 5.2: Topo bằng DFS (đảo thứ tự kết thúc)

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n = 6;
vector<int> ke[10], kq;
bool vis[10];
void dfs(int u) { vis[u] = true; for (int v : ke[u]) if (!vis[v]) dfs(v); kq.push_back(u); }

int main() {
    int e[][2] = {{5,2},{5,0},{4,0},{4,1},{2,3},{3,1}};
    for (auto &c : e) ke[c[0]].push_back(c[1]);
    for (int u = 0; u < n; u++) if (!vis[u]) dfs(u);
    reverse(kq.begin(), kq.end());
    for (int x : kq) cout << x << " ";
    cout << endl;
    return 0;
}
```

## Dạng 5.3: Đường đi dài nhất và đếm đường đi trên DAG

Duyệt theo thứ tự topo, cập nhật `d[v] = max(d[v], d[u] + w)` (hoặc `cnt[v] += cnt[u]`).

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int n = 5, vao[10];
vector<pair<int,int>> ke[10];

int main() {
    int e[][3] = {{1,2,3},{1,3,2},{2,4,4},{3,4,1},{4,5,2}};
    for (auto &c : e) { ke[c[0]].push_back({c[1], c[2]}); vao[c[1]]++; }
    vector<long long> dai(n + 1, -1e18), dem(n + 1, 0);
    dai[1] = 0; dem[1] = 1;
    queue<int> q;
    for (int u = 1; u <= n; u++) if (!vao[u]) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto [v, w] : ke[u]) {
            if (dai[u] > -1e17) dai[v] = max(dai[v], dai[u] + w);
            dem[v] += dem[u];
            if (--vao[v] == 0) q.push(v);
        }
    }
    cout << dai[5] << " " << dem[5] << endl;         // 9 2
    return 0;
}
```

---

# 6. ĐỒ THỊ EULER

**Điều kiện** (đồ thị liên thông trên các đỉnh có cạnh):

| | Chu trình Euler | Đường đi Euler |
|---|---|---|
| Vô hướng | mọi đỉnh bậc chẵn | đúng 0 hoặc 2 đỉnh bậc lẻ (nếu 2: xuất phát từ một đỉnh bậc lẻ) |
| Có hướng | `in(u) = out(u)` ∀u | một đỉnh `out − in = 1` (đầu), một đỉnh `in − out = 1` (cuối), còn lại cân bằng |

**Thuật toán Hierholzer**: DFS theo cạnh chưa dùng, **thêm đỉnh vào kết quả khi hết cạnh** (hậu thứ tự), rồi đảo ngược. O(V + E).

## Dạng 6.1: Chu trình / đường đi Euler trên đồ thị vô hướng

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n = 5, m = 6, ptr[10];
vector<pair<int,int>> ke[10];                        // (đỉnh kề, id cạnh)
bool used[20];
vector<int> res;

void euler(int u) {
    while (ptr[u] < (int)ke[u].size()) {
        auto [v, id] = ke[u][ptr[u]++];
        if (used[id]) continue;
        used[id] = true;
        euler(v);
    }
    res.push_back(u);
}
int main() {
    int e[][2] = {{1,2},{2,3},{3,1},{1,4},{4,5},{5,1}};
    for (int i = 0; i < m; i++) {
        ke[e[i][0]].push_back({e[i][1], i});
        ke[e[i][1]].push_back({e[i][0], i});
    }
    int le = 0, bd = 1;
    for (int u = 1; u <= n; u++) if (ke[u].size() % 2) { le++; bd = u; }     // đỉnh bậc lẻ làm điểm đầu
    if (le != 0 && le != 2) { cout << "Khong co duong di Euler" << endl; return 0; }
    euler(bd);
    if ((int)res.size() != m + 1) { cout << "Do thi khong lien thong" << endl; return 0; }
    reverse(res.begin(), res.end());
    for (int u : res) cout << u << " ";
    cout << endl;                                    // một chu trình Euler, ví dụ 1 2 3 1 4 5 1
    return 0;
}
```

## Dạng 6.2: Đường đi Euler trên đồ thị có hướng

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n = 4, m = 4, ptr[10], in_[10], out_[10];
vector<int> ke[10], res;

void euler(int u) {
    while (ptr[u] < (int)ke[u].size()) euler(ke[u][ptr[u]++]);
    res.push_back(u);
}
int main() {
    int e[][2] = {{1,2},{2,3},{3,1},{3,4}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); out_[c[0]]++; in_[c[1]]++; }
    int dau = 1, bdau = 0, bcuoi = 0;
    for (int u = 1; u <= n; u++) {
        if (out_[u] - in_[u] == 1) { bdau++; dau = u; }
        else if (in_[u] - out_[u] == 1) bcuoi++;
        else if (in_[u] != out_[u]) { cout << "Khong co" << endl; return 0; }
    }
    if (!((bdau == 0 && bcuoi == 0) || (bdau == 1 && bcuoi == 1))) { cout << "Khong co" << endl; return 0; }
    euler(dau);
    if ((int)res.size() != m + 1) { cout << "Khong co" << endl; return 0; }
    reverse(res.begin(), res.end());
    for (int u : res) cout << u << " ";
    cout << endl;                                    // 3 1 2 3 4
    return 0;
}
```

---

# 7. ĐỒ THỊ HAMILTON

**Bài toán NP-khó**: không có thuật toán đa thức đã biết. Với n ≤ 20: **bitmask DP** O(2ⁿ · n) (hoặc O(2ⁿ · n²)); quay lui xem tài liệu quay lui.

## Dạng 7.1: Tồn tại đường đi Hamilton (bitmask DP)

`F[mask]` = tập các đỉnh `i` sao cho tồn tại đường đi đi qua đúng các đỉnh trong `mask` và kết thúc tại `i` (lưu bằng bitmask).

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 5;
    int adj[5] = {0};                                // adj[i] = bitmask các đỉnh kề i (đánh số 0..n-1)
    int e[][2] = {{0,1},{1,2},{2,3},{3,4},{0,2}};
    for (auto &c : e) { adj[c[0]] |= 1 << c[1]; adj[c[1]] |= 1 << c[0]; }
    int F[1 << 5] = {};
    for (int i = 0; i < n; i++) F[1 << i] = 1 << i;
    for (int mask = 1; mask < (1 << n); mask++)
        for (int i = 0; i < n; i++)
            if (F[mask] >> i & 1)
                for (int j = 0; j < n; j++)
                    if (!(mask >> j & 1) && (adj[i] >> j & 1)) F[mask | (1 << j)] |= 1 << j;
    cout << (F[(1 << n) - 1] != 0) << endl;          // 1 (0-1-2-3-4)
    return 0;
}
```

---

# 8. CÂY KHUNG NHỎ NHẤT VÀ DSU

## Dạng 8.1: DSU (Union-Find) – hợp nhất và truy vấn tập

Nén đường đi + hợp theo kích thước ⇒ gần O(1) mỗi thao tác (O(α(n))).

```cpp
#include <iostream>
#include <numeric>
using namespace std;

int cha[100], sz[100];
int tim(int x) { return cha[x] == x ? x : cha[x] = tim(cha[x]); }
bool hop(int a, int b) {
    a = tim(a); b = tim(b);
    if (a == b) return false;
    if (sz[a] < sz[b]) swap(a, b);
    cha[b] = a; sz[a] += sz[b];
    return true;
}
int main() {
    int n = 6;
    for (int i = 1; i <= n; i++) { cha[i] = i; sz[i] = 1; }
    int soTP = n;
    int e[][2] = {{1,2},{2,3},{4,5},{3,1}};          // cạnh (3,1) tạo chu trình
    for (auto &c : e) {
        if (hop(c[0], c[1])) soTP--;
        else cout << "Canh " << c[0] << "-" << c[1] << " tao chu trinh" << endl;
    }
    cout << soTP << " " << sz[tim(1)] << endl;       // 3 3
    return 0;
}
```

## Dạng 8.2: Kruskal (sắp cạnh + DSU) – O(E log E)

**Dùng khi**: đồ thị thưa, đã có danh sách cạnh. **Tham lam**: thêm cạnh nhỏ nhất không tạo chu trình.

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
    int tong = 0, dem = 0;
    for (auto &c : e) {
        int a = tim(c.u), b = tim(c.v);
        if (a != b) { cha[b] = a; tong += c.w; dem++; cout << c.u << "-" << c.v << " "; }
    }
    cout << "\nTong: " << tong << (dem == n - 1 ? "" : " (do thi khong lien thong)") << endl;   // 1-2 2-3 3-4 3-5 ; 12
    return 0;
}
```
> Cây khung **lớn nhất**: sắp giảm dần. Đồ thị không liên thông → **rừng khung** (`dem < n − 1`).

## Dạng 8.3: Prim (hàng đợi ưu tiên) – O(E log V)

**Dùng khi**: đồ thị dày, có danh sách kề.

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
    cout << tong << endl;                            // 12
    return 0;
}
```

## Dạng 8.4: Cây khung bằng DFS/BFS (đồ thị không trọng số)

Các cạnh `(cha[v], v)` được tạo khi DFS/BFS phát hiện đỉnh mới tạo thành cây khung (xem mục 2.1).

## Dạng 8.5: Biến thể hay gặp

| Biến thể | Cách giải |
|---|---|
| Cây khung lớn nhất | Kruskal sắp giảm dần |
| Cạnh đã có sẵn (miễn phí) | `hop()` các cạnh đó trước, rồi chạy Kruskal |
| Cây khung nhỏ nhất thứ hai | thử bỏ từng cạnh của MST và dựng lại (O(V·E log E)) hoặc LCA + max cạnh trên đường |
| Bottleneck (đường đi có cạnh lớn nhất nhỏ nhất) | đường đi trong MST |
| Chia thành k cụm, khoảng cách cụm lớn nhất | Kruskal dừng khi còn k thành phần |

---

# 9. ĐƯỜNG ĐI NGẮN NHẤT

| Thuật toán | Bài toán | Độ phức tạp | Trọng số âm |
|---|---|---|---|
| BFS | 1 nguồn, không trọng số | O(V + E) | — |
| BFS 0–1 | 1 nguồn, trọng số 0/1 | O(V + E) | — |
| **Dijkstra** | 1 nguồn, trọng số ≥ 0 | O((V + E) log V) | **Không** |
| **Bellman-Ford** | 1 nguồn, phát hiện chu trình âm | O(V · E) | Có |
| SPFA | Bellman-Ford dùng queue | O(V · E) xấu nhất, thường nhanh | Có |
| DAG + topo | 1 nguồn trên DAG | O(V + E) | Có |
| **Floyd–Warshall** | mọi cặp đỉnh | O(V³) | Có (không chu trình âm) |

## Dạng 9.1: Dijkstra (priority_queue, truy vết)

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
        if (du > d[u]) continue;                     // bản ghi cũ
        for (auto [v, w] : ke[u])
            if (d[u] + w < d[v]) { d[v] = d[u] + w; cha[v] = u; pq.push({d[v], v}); }
    }
    for (int u = 1; u <= n; u++) cout << d[u] << " ";          // 0 7 3 9 14
    cout << endl;
    vector<int> p;
    for (int v = 5; v != 1; v = cha[v]) p.push_back(v);
    p.push_back(1); reverse(p.begin(), p.end());
    for (int v : p) cout << v << " ";                          // 1 3 2 4 5
    cout << endl;
    return 0;
}
```

## Dạng 9.2: Dijkstra – đếm số đường đi ngắn nhất

Khi `d[u] + w == d[v]` thì `cnt[v] += cnt[u]`; khi `<` thì `cnt[v] = cnt[u]`.

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

typedef pair<int,int> pii;
vector<pii> ke[10];

int main() {
    int n = 4;
    int e[][3] = {{1,2,1},{1,3,1},{2,4,1},{3,4,1}};
    for (auto &c : e) { ke[c[0]].push_back({c[1], c[2]}); ke[c[1]].push_back({c[0], c[2]}); }
    vector<int> d(n + 1, 1e9); vector<long long> cnt(n + 1, 0);
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    d[1] = 0; cnt[1] = 1; pq.push({0, 1});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du > d[u]) continue;
        for (auto [v, w] : ke[u]) {
            if (d[u] + w < d[v]) { d[v] = d[u] + w; cnt[v] = cnt[u]; pq.push({d[v], v}); }
            else if (d[u] + w == d[v]) cnt[v] += cnt[u];
        }
    }
    cout << d[4] << " " << cnt[4] << endl;           // 2 2
    return 0;
}
```

## Dạng 9.3: Bellman-Ford (trọng số âm, phát hiện chu trình âm)

Lặp V − 1 lần nới lỏng mọi cạnh; nếu lần thứ V vẫn nới lỏng được → có chu trình âm (đến được từ nguồn).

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
    else for (int u = 1; u <= n; u++) cout << d[u] << " ";          // 0 2 7 4 -2
    cout << endl;
    return 0;
}
```

## Dạng 9.4: SPFA (Bellman-Ford dùng hàng đợi)

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<pair<int,int>> ke[100];

int main() {
    int n = 5;
    int e[][3] = {{1,2,6},{1,3,7},{2,3,8},{2,4,5},{2,5,-4},{3,4,-3},{3,5,9},{4,2,-2},{5,4,7},{5,1,2}};
    for (auto &c : e) ke[c[0]].push_back({c[1], c[2]});
    vector<int> d(n + 1, 1e9), dem(n + 1, 0); vector<bool> trongQ(n + 1, false);
    queue<int> q; d[1] = 0; q.push(1); trongQ[1] = true;
    bool am = false;
    while (!q.empty() && !am) {
        int u = q.front(); q.pop(); trongQ[u] = false;
        for (auto [v, w] : ke[u])
            if (d[u] + w < d[v]) {
                d[v] = d[u] + w;
                if (!trongQ[v]) {
                    q.push(v); trongQ[v] = true;
                    if (++dem[v] > n) am = true;     // vào queue quá n lần → chu trình âm
                }
            }
    }
    if (am) cout << "Co chu trinh am";
    else for (int u = 1; u <= n; u++) cout << d[u] << " ";          // 0 2 7 4 -2
    cout << endl;
    return 0;
}
```

## Dạng 9.5: Floyd–Warshall (mọi cặp, có truy vết)

> **Vòng lặp `k` phải ở ngoài cùng.** Truy vết bằng mảng `nxt[i][j]` (đỉnh kế tiếp sau `i` trên đường ngắn nhất tới `j`).

```cpp
#include <iostream>
using namespace std;

const int INF = 1e9;
int n = 4, d[10][10], nxt[10][10];

int main() {
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++) { d[i][j] = (i == j) ? 0 : INF; nxt[i][j] = j; }
    int e[][3] = {{1,2,5},{2,3,3},{3,4,1},{1,4,10}};
    for (auto &c : e) {
        d[c[0]][c[1]] = d[c[1]][c[0]] = c[2];
        nxt[c[0]][c[1]] = c[1]; nxt[c[1]][c[0]] = c[0];
    }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (d[i][k] < INF && d[k][j] < INF && d[i][k] + d[k][j] < d[i][j]) {
                    d[i][j] = d[i][k] + d[k][j];
                    nxt[i][j] = nxt[i][k];
                }
    cout << d[1][4] << endl;                         // 9
    for (int u = 1; u != 4; u = nxt[u][4]) cout << u << " ";
    cout << 4 << endl;                               // 1 2 3 4
    return 0;
}
```

**Bao đóng bắc cầu (Warshall)** – kiểm tra `i` có đến được `j` hay không:

```cpp
#include <iostream>
using namespace std;

int main() {
    int n = 4;
    bool r[5][5] = {};
    int e[][2] = {{1,2},{2,3},{3,4}};
    for (auto &c : e) r[c[0]][c[1]] = true;
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) r[i][j] = r[i][j] || (r[i][k] && r[k][j]);
    cout << r[1][4] << r[4][1] << endl;              // 10
    return 0;
}
```

## Dạng 9.6: Đường đi ngắn nhất trên DAG

Duyệt theo thứ tự topo, nới lỏng các cạnh ra – O(V + E), **chấp nhận trọng số âm**. (Cài đặt như mục 5.3 với `min` thay `max`.)

---

# 10. LUỒNG CỰC ĐẠI VÀ GHÉP CẶP

## Dạng 10.1: Luồng cực đại – Edmonds-Karp (Ford-Fulkerson + BFS), O(V · E²)

Lặp: BFS tìm **đường tăng luồng** trên đồ thị thặng dư; tăng luồng theo cạnh có sức chứa còn lại nhỏ nhất; dừng khi không còn đường. **Luồng cực đại = lát cắt nhỏ nhất.**

```cpp
#include <iostream>
#include <queue>
#include <cstring>
#include <algorithm>
using namespace std;

const int N = 6;
int cap[N][N];

int maxFlow(int s, int t) {
    int tong = 0;
    while (true) {
        int cha[N]; memset(cha, -1, sizeof(cha));
        cha[s] = s;
        queue<int> q; q.push(s);
        while (!q.empty() && cha[t] == -1) {
            int u = q.front(); q.pop();
            for (int v = 0; v < N; v++)
                if (cha[v] == -1 && cap[u][v] > 0) { cha[v] = u; q.push(v); }
        }
        if (cha[t] == -1) break;                     // hết đường tăng
        int f = 1e9;
        for (int v = t; v != s; v = cha[v]) f = min(f, cap[cha[v]][v]);
        for (int v = t; v != s; v = cha[v]) { cap[cha[v]][v] -= f; cap[v][cha[v]] += f; }
        tong += f;
    }
    return tong;
}
int main() {
    int e[][3] = {{0,1,16},{0,2,13},{1,2,10},{2,1,4},{1,3,12},{3,2,9},{2,4,14},{4,3,7},{3,5,20},{4,5,4}};
    for (auto &c : e) cap[c[0]][c[1]] = c[2];
    cout << maxFlow(0, 5) << endl;                   // 23
    return 0;
}
```

## Dạng 10.2: Ghép cặp cực đại trên đồ thị hai phía (Kuhn), O(V · E)

Với mỗi đỉnh trái, tìm **đường tăng** bằng DFS: thử nối với đỉnh phải, nếu đỉnh phải đã được ghép thì thử "đẩy" đỉnh ghép cũ sang đỉnh khác.

```cpp
#include <iostream>
#include <vector>
#include <cstring>
using namespace std;

int nTrai = 3, nPhai = 3, ghep[10];
vector<int> ke[10];
bool vis[10];

bool thu(int u) {
    for (int v : ke[u]) {
        if (vis[v]) continue;
        vis[v] = true;
        if (ghep[v] == -1 || thu(ghep[v])) { ghep[v] = u; return true; }
    }
    return false;
}
int main() {
    ke[0] = {0, 1}; ke[1] = {0}; ke[2] = {1, 2};
    memset(ghep, -1, sizeof(ghep));
    int kq = 0;
    for (int u = 0; u < nTrai; u++) { memset(vis, 0, sizeof(vis)); if (thu(u)) kq++; }
    cout << kq << endl;                              // 3
    return 0;
}
```
> **Định lý König**: trong đồ thị hai phía, ghép cực đại = phủ đỉnh cực tiểu; tập độc lập cực đại = `V − ghép cực đại`.

---

# 11. BÀI TOÁN TRÊN CÂY

## Dạng 11.1: Đường kính cây bằng hai lần BFS

BFS từ một đỉnh bất kỳ → đỉnh xa nhất `a`; BFS từ `a` → đỉnh xa nhất `b`; `dist(a, b)` là đường kính. (Đúng với trọng số không âm khi dùng DFS thay BFS.)

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int n = 6;
vector<int> ke[10];

pair<int,int> bfs(int s) {                           // (đỉnh xa nhất, khoảng cách)
    vector<int> d(n + 1, -1);
    queue<int> q; q.push(s); d[s] = 0;
    int xa = s;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (d[u] > d[xa]) xa = u;
        for (int v : ke[u]) if (d[v] == -1) { d[v] = d[u] + 1; q.push(v); }
    }
    return {xa, d[xa]};
}
int main() {
    int e[][2] = {{1,2},{1,3},{2,4},{2,5},{5,6}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); ke[c[1]].push_back(c[0]); }
    int a = bfs(1).first;
    cout << bfs(a).second << endl;                   // 4
    return 0;
}
```

## Dạng 11.2: Tổ tiên chung gần nhất (LCA) bằng nhảy nhị phân – O(log n) mỗi truy vấn

`up[k][v]` = tổ tiên cách `v` `2^k` bước.

```cpp
#include <iostream>
#include <vector>
using namespace std;

const int LOG = 5;
int n = 6, up[LOG][10], dep[10];
vector<int> ke[10];

void dfs(int u, int cha) {
    up[0][u] = cha;
    for (int k = 1; k < LOG; k++) up[k][u] = up[k-1][up[k-1][u]];
    for (int v : ke[u]) if (v != cha) { dep[v] = dep[u] + 1; dfs(v, u); }
}
int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int k = LOG - 1; k >= 0; k--) if (dep[a] - (1 << k) >= dep[b]) a = up[k][a];
    if (a == b) return a;
    for (int k = LOG - 1; k >= 0; k--) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
    return up[0][a];
}
int main() {
    int e[][2] = {{1,2},{1,3},{2,4},{2,5},{5,6}};
    for (auto &c : e) { ke[c[0]].push_back(c[1]); ke[c[1]].push_back(c[0]); }
    dfs(1, 1);                                       // gốc 1 có cha là chính nó
    cout << lca(4, 6) << " " << lca(3, 6) << endl;   // 2 1
    int a = 4, b = 6;                                // khoảng cách giữa hai đỉnh
    cout << dep[a] + dep[b] - 2 * dep[lca(a, b)] << endl;           // 3
    return 0;
}
```

---

# 12. BẢNG NHẬN DẠNG ĐỀ BÀI

| Dấu hiệu trong đề | Thuật toán | Mục |
|---|---|---|
| "Đếm nhóm / thành phần / hòn đảo", "có đường đi giữa u, v?" | DFS/BFS hoặc DSU | 2.3, 2.4, 8.1 |
| "Đường ngắn nhất", đồ thị/lưới **không** trọng số | BFS | 2.1, 2.5 |
| Trọng số chỉ 0 hoặc 1 | BFS 0–1 (deque) | 2.7 |
| "Khoảng cách tới nguồn gần nhất" (nhiều nguồn) | BFS đa nguồn | 2.6 |
| Trọng số ≥ 0, một nguồn | Dijkstra | 9.1 |
| Có cạnh âm, phát hiện chu trình âm | Bellman-Ford / SPFA | 9.3, 9.4 |
| Mọi cặp đỉnh, V ≤ 400 | Floyd–Warshall | 9.5 |
| Có thể đến được không (bao đóng) | Warshall / DFS | 9.5 |
| "Đếm số đường đi ngắn nhất" | Dijkstra/BFS + `cnt` | 9.2 |
| "Nối tất cả với chi phí nhỏ nhất" | Kruskal / Prim | 8 |
| "Thứ tự thực hiện, A phải trước B", chu trình phụ thuộc | Sắp xếp topo (Kahn) | 5.1 |
| "Đường dài nhất / đếm đường" trên DAG | QHĐ theo thứ tự topo | 5.3 |
| "Đi qua mỗi **cạnh** đúng một lần" | Euler (Hierholzer) | 6 |
| "Đi qua mỗi **đỉnh** đúng một lần", n ≤ 20 | Hamilton (bitmask) | 7 |
| "Chia hai nhóm không xung đột", "chu trình lẻ" | Đồ thị hai phía (BFS 2 màu) | 3.2 |
| "Nhóm đỉnh đến được lẫn nhau" (có hướng) | SCC (Kosaraju/Tarjan) | 4.1 |
| "Đường/đỉnh nào mà bỏ đi thì mất liên thông" | Cầu, khớp | 4.2 |
| "Lưu lượng tối đa", "cắt nhỏ nhất" | Luồng (Edmonds-Karp/Dinic) | 10.1 |
| "Ghép người–việc không trùng" | Ghép cặp (Kuhn) / luồng | 10.2 |
| "Khoảng cách xa nhất trong cây" | đường kính (2 BFS) | 11.1 |
| "Đường đi giữa hai nút trong cây", tổ tiên chung | LCA | 11.2 |

**Chọn cách biểu diễn theo giới hạn**: V ≤ 2000 và đồ thị dày → ma trận kề; còn lại → **danh sách kề** (`vector<pair<int,int>>`). V, E ~ 10⁵–10⁶ → dùng `ios::sync_with_stdio(false)`, tránh đệ quy sâu (chuyển sang stack/BFS).

---

# 13. LỖI SINH VIÊN HAY MẮC

1. **Quên reset** `daTham[]`, `d[]`, `cha[]`, `ke[]` giữa các test.
2. **Lệch chỉ số** 0-based / 1-based; mảng quá nhỏ (cần `n + 1` phần tử, ma trận kề `[n+1][n+1]`).
3. **Đồ thị vô hướng**: quên thêm cạnh theo cả hai chiều.
4. **BFS**: đánh dấu `daTham` khi *lấy ra* khỏi queue (đúng là khi *đẩy vào*) → một đỉnh vào queue nhiều lần, chậm và sai khoảng cách.
5. **Dijkstra với trọng số âm** (sai); không bỏ qua bản ghi cũ `if (du > d[u]) continue;` (chậm).
6. **Tràn số / `INF`**: cộng hai `INF` gây tràn; kiểm tra `d[x] < INF` trước khi cộng (Floyd, Bellman-Ford). Dùng `long long` khi tổng đường lớn.
7. **Floyd**: đặt vòng `k` ở trong cùng → sai.
8. **Phát hiện chu trình vô hướng**: quên loại trừ **đỉnh cha** → báo nhầm; với cạnh song song phải dùng id cạnh.
9. **Phát hiện chu trình có hướng**: dùng mảng `visited` hai trạng thái thay vì **ba màu** → báo nhầm với cạnh chéo/xuôi.
10. **Topo**: quên kiểm tra `kq.size() < n` (có chu trình); dùng `queue` khi đề đòi thứ tự từ điển nhỏ nhất (cần `priority_queue`).
11. **Kruskal**: quên nén đường đi trong DSU (chậm); quên kiểm tra đủ `n − 1` cạnh (đồ thị không liên thông).
12. **Prim** dùng `priority_queue` mặc định (max-heap) thay vì `greater<>`.
13. **Euler**: kiểm tra điều kiện bậc nhưng **quên kiểm tra liên thông**; không đảo ngược kết quả Hierholzer; không đánh dấu cạnh đã dùng ở đồ thị vô hướng (đi lại cạnh theo chiều ngược).
14. **Tarjan cầu/khớp**: so sánh `low[v] >= tin[u]` (khớp) và `low[v] > tin[u]` (cầu) bị lẫn; xử lý riêng **gốc** (khớp nếu ≥ 2 con).
15. **SCC**: quên đảo chiều đồ thị ở lượt hai của Kosaraju; duyệt sai thứ tự (phải giảm dần theo thời điểm kết thúc).
16. **Đệ quy sâu** khi V ~ 10⁵–10⁶ (đồ thị dạng đường thẳng) → tràn stack; chuyển DFS sang dùng stack tường minh.
17. **Lưới**: kiểm tra biên **sau** khi truy cập mảng; quên `d == -1` (đã thăm) khi BFS.
18. **Nhầm BFS và Dijkstra** khi trọng số khác 1 (BFS chỉ đúng với trọng số bằng nhau).
19. **Hamilton ≠ Euler**: Euler (qua mọi cạnh) có thuật toán O(E); Hamilton (qua mọi đỉnh) là NP-khó.
20. **Luồng**: quên thêm **cạnh ngược** (sức chứa 0) vào đồ thị thặng dư → không "hoàn lại" luồng.

---

## Tài liệu tham khảo

- Nguyễn Duy Phương, Nguyễn Mạnh Sơn. *Bài giảng Cấu trúc dữ liệu và giải thuật*, Chương 6 (Đồ thị). Học viện Công nghệ Bưu chính Viễn thông, 2020.
- Cormen, Leiserson, Rivest, Stein. *Introduction to Algorithms*, các chương Graph Algorithms.
- Sedgewick, Wayne. *Algorithms*, chương Graphs.
- Halim. *Competitive Programming* (phần Graph).
