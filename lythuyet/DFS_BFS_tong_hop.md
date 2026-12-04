# TỔNG HỢP DFS – BFS VÀ CÁC THUẬT TOÁN LIÊN QUAN (C++)

> Chỉ gồm các hàm chính, không có `main`. Đỉnh đánh số từ **1..n**.

---

## 0. Khi nào dùng DFS, khi nào dùng BFS?

| Bài toán | Dùng | Lý do |
|---|---|---|
| Đường đi ngắn nhất (số cạnh) trên đồ thị **không trọng số** | **BFS** | BFS thăm theo lớp → lần đầu chạm đỉnh là khoảng cách nhỏ nhất |
| Loang trên lưới, mê cung, số bước ít nhất | **BFS** | Như trên |
| Nhiều nguồn cùng lan (lửa cháy, virus, khoảng cách tới ô gần nhất) | **BFS đa nguồn** | Đẩy tất cả nguồn vào queue ban đầu |
| Trọng số chỉ 0/1 | **0-1 BFS** | Deque, O(n + m) |
| Trọng số dương bất kỳ | **Dijkstra** | BFS mở rộng với priority_queue |
| Đếm thành phần liên thông, flood fill | Cả hai | BFS an toàn hơn khi n lớn (không tràn stack) |
| Kiểm tra đồ thị hai phía | Cả hai | Tô 2 màu |
| Phát hiện chu trình (đặc biệt **có hướng**) | **DFS** | Cần biết đỉnh đang nằm trên ngăn xếp đệ quy |
| Sắp xếp topo | DFS hoặc **Kahn (BFS)** | Kahn tiện để phát hiện chu trình và lấy thứ tự từ điển nhỏ nhất |
| Cầu, khớp, thành phần liên thông mạnh (SCC) | **DFS** | Dựa vào thứ tự thăm `num` và `low` |
| Bài toán trên cây: kích thước cây con, độ sâu, LCA, Euler tour | **DFS** | Cấu trúc cha–con tự nhiên của đệ quy |
| Đường kính cây | BFS/DFS 2 lần | Đỉnh xa nhất của đỉnh xa nhất |
| Quay lui, liệt kê mọi đường đi/cấu hình | **DFS** | Bản chất là đệ quy quay lui |

**Ghi nhớ nhanh:**
- **BFS** dùng **queue** và **"gần nhất trước"**. Chọn BFS khi cần **ngắn nhất**.
- **DFS** dùng **stack/đệ quy** và **"đi sâu rồi quay lui"**. Chọn DFS khi cần **cấu trúc**: chu trình, topo, cầu/khớp, SCC, cây.
- Độ phức tạp của cả hai là **O(n + m)**.
- DFS đệ quy trên đồ thị dạng đường dài 10⁵–10⁶ đỉnh có thể tràn stack. Khi đó dùng DFS khử đệ quy hoặc BFS.

---

## 1. Khai báo chung

```cpp
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const long long INF = 1e18;
const long long MOD = 1e9 + 7;

int n, m;
vector<int> adj[MAXN];                    // không trọng số
vector<pair<int,int>> wadj[MAXN];         // có trọng số: (v, w)
bool vis[MAXN];

void resetGraph() {                       // dùng khi có nhiều test
    for (int i = 0; i <= n; i++) { adj[i].clear(); wadj[i].clear(); vis[i] = false; }
}
```

---

## 2. BFS cơ bản + truy vết đường đi

```cpp
int dist_[MAXN], par[MAXN];

void bfs(int s) {
    fill(dist_, dist_ + n + 1, -1);
    queue<int> q;
    dist_[s] = 0; par[s] = 0; q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) if (dist_[v] == -1) {
            dist_[v] = dist_[u] + 1;
            par[v] = u;
            q.push(v);
        }
    }
}

// Gọi sau bfs(s). Trả về đường đi s -> t, rỗng nếu không tới được
vector<int> getPath(int t) {
    if (dist_[t] == -1) return {};
    vector<int> path;
    for (int v = t; v != 0; v = par[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}
```

## 3. BFS đa nguồn

```cpp
void multiSourceBFS(const vector<int>& sources) {
    fill(dist_, dist_ + n + 1, -1);
    queue<int> q;
    for (int s : sources) { dist_[s] = 0; q.push(s); }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : adj[u]) if (dist_[v] == -1) {
            dist_[v] = dist_[u] + 1;
            q.push(v);
        }
    }
}
```

## 4. BFS trên lưới

```cpp
int R, C;
vector<string> g;                          // '#' là ô cấm
const int dx[4] = {-1, 1, 0, 0};
const int dy[4] = {0, 0, -1, 1};

bool inside(int x, int y) { return x >= 0 && x < R && y >= 0 && y < C; }

vector<vector<int>> bfsGrid(int sx, int sy) {
    vector<vector<int>> d(R, vector<int>(C, -1));
    queue<pair<int,int>> q;
    d[sx][sy] = 0; q.push({sx, sy});
    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (inside(nx, ny) && g[nx][ny] != '#' && d[nx][ny] == -1) {
                d[nx][ny] = d[x][y] + 1;
                q.push({nx, ny});
            }
        }
    }
    return d;
}

// Đếm số vùng liên thông (flood fill) trên lưới
int countRegions() {
    vector<vector<bool>> seen(R, vector<bool>(C, false));
    int cnt = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) if (g[i][j] != '#' && !seen[i][j]) {
            cnt++;
            queue<pair<int,int>> q; q.push({i, j}); seen[i][j] = true;
            while (!q.empty()) {
                auto [x, y] = q.front(); q.pop();
                for (int k = 0; k < 4; k++) {
                    int nx = x + dx[k], ny = y + dy[k];
                    if (inside(nx, ny) && g[nx][ny] != '#' && !seen[nx][ny]) {
                        seen[nx][ny] = true; q.push({nx, ny});
                    }
                }
            }
        }
    return cnt;
}
```

## 5. 0-1 BFS (trọng số 0 hoặc 1)

```cpp
vector<long long> bfs01(int s) {
    vector<long long> d(n + 1, INF);
    deque<int> dq;
    d[s] = 0; dq.push_back(s);
    while (!dq.empty()) {
        int u = dq.front(); dq.pop_front();
        for (auto [v, w] : wadj[u]) if (d[u] + w < d[v]) {
            d[v] = d[u] + w;
            if (w == 0) dq.push_front(v);
            else        dq.push_back(v);
        }
    }
    return d;
}
```

## 6. Dijkstra (BFS mở rộng cho trọng số không âm)

```cpp
vector<long long> dijkstra(int s) {
    vector<long long> d(n + 1, INF);
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq;
    d[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop();
        if (du != d[u]) continue;          // bỏ bản ghi cũ
        for (auto [v, w] : wadj[u]) if (d[u] + w < d[v]) {
            d[v] = d[u] + w;
            pq.push({d[v], v});
        }
    }
    return d;
}
```

---

## 7. DFS đệ quy + thời điểm vào/ra

```cpp
int tin[MAXN], tout[MAXN], timer_ = 0;

void dfs(int u) {
    vis[u] = true;
    tin[u] = ++timer_;
    for (int v : adj[u]) if (!vis[v]) dfs(v);
    tout[u] = timer_;
}

// u là tổ tiên của v (trong cây DFS)?
bool isAncestor(int u, int v) {
    return tin[u] <= tin[v] && tout[v] <= tout[u];
}
```

## 8. DFS khử đệ quy (tránh tràn stack, giữ đúng thứ tự như đệ quy)

```cpp
int itNext[MAXN];                          // chỉ số đỉnh kề tiếp theo cần xét

void dfsIterative(int s) {
    stack<int> st;
    st.push(s); vis[s] = true; itNext[s] = 0;
    while (!st.empty()) {
        int u = st.top();
        if (itNext[u] < (int)adj[u].size()) {
            int v = adj[u][itNext[u]++];
            if (!vis[v]) { vis[v] = true; itNext[v] = 0; st.push(v); }
        } else {
            st.pop();                      // u đã duyệt xong (tương đương "tout")
        }
    }
}
```

---

## 9. Đếm và gán nhãn thành phần liên thông

```cpp
int comp[MAXN];

int countComponents() {
    fill(comp, comp + n + 1, 0);
    int c = 0;
    for (int i = 1; i <= n; i++) if (!comp[i]) {
        c++;
        queue<int> q; q.push(i); comp[i] = c;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) if (!comp[v]) { comp[v] = c; q.push(v); }
        }
    }
    return c;
}
```

## 10. Kiểm tra đồ thị hai phía

```cpp
int color_[MAXN];

bool isBipartite() {
    fill(color_, color_ + n + 1, -1);
    for (int s = 1; s <= n; s++) if (color_[s] == -1) {
        queue<int> q; q.push(s); color_[s] = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (color_[v] == -1) { color_[v] = color_[u] ^ 1; q.push(v); }
                else if (color_[v] == color_[u]) return false;   // có chu trình lẻ
            }
        }
    }
    return true;
}
```

## 11. Phát hiện chu trình

### 11.1. Đồ thị vô hướng

```cpp
// Gọi: dfsCycleUndirected(i, 0) với mỗi i chưa thăm
// Lưu ý: nếu có cạnh lặp (đa đồ thị) phải bỏ qua theo ID cạnh, không theo đỉnh cha
bool dfsCycleUndirected(int u, int p) {
    vis[u] = true;
    for (int v : adj[u]) {
        if (v == p) continue;
        if (vis[v]) return true;
        if (dfsCycleUndirected(v, u)) return true;
    }
    return false;
}
```

### 11.2. Đồ thị có hướng (3 màu) + truy vết chu trình

```cpp
int col[MAXN], parC[MAXN];                 // 0: chưa thăm, 1: đang thăm, 2: xong
int cycStart = -1, cycEnd = -1;

bool dfsCycleDirected(int u) {
    col[u] = 1;
    for (int v : adj[u]) {
        if (col[v] == 0) {
            parC[v] = u;
            if (dfsCycleDirected(v)) return true;
        } else if (col[v] == 1) {          // cạnh ngược
            cycStart = v; cycEnd = u;
            return true;
        }
    }
    col[u] = 2;
    return false;
}

// Gọi sau khi dfsCycleDirected trả về true
vector<int> getCycle() {
    vector<int> c;
    c.push_back(cycStart);
    for (int v = cycEnd; v != cycStart; v = parC[v]) c.push_back(v);
    c.push_back(cycStart);
    reverse(c.begin(), c.end());           // cycStart -> ... -> cycEnd -> cycStart
    return c;
}
```

---

## 12. Sắp xếp topo

### 12.1. Kahn (BFS)

```cpp
// Trả về thứ tự topo; nếu size < n thì đồ thị có chu trình
vector<int> topoKahn() {
    vector<int> indeg(n + 1, 0), order;
    for (int u = 1; u <= n; u++) for (int v : adj[u]) indeg[v]++;
    queue<int> q;                          // thay bằng min-heap nếu cần thứ tự từ điển nhỏ nhất
    for (int u = 1; u <= n; u++) if (indeg[u] == 0) q.push(u);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
    }
    return order;
}
```

### 12.2. Theo DFS (giả sử đồ thị là DAG)

```cpp
vector<int> topoOrder;

void dfsTopo(int u) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfsTopo(v);
    topoOrder.push_back(u);                // thêm khi đã xong mọi con
}

vector<int> topoDFS() {
    fill(vis, vis + n + 1, false);
    topoOrder.clear();
    for (int i = 1; i <= n; i++) if (!vis[i]) dfsTopo(i);
    reverse(topoOrder.begin(), topoOrder.end());
    return topoOrder;
}
```

## 13. Quy hoạch động trên DAG

```cpp
// Số đường đi từ s đến t (mod MOD)
long long countPathsDAG(int s, int t) {
    vector<int> ord = topoKahn();
    vector<long long> f(n + 1, 0);
    f[s] = 1;
    for (int u : ord) for (int v : adj[u]) f[v] = (f[v] + f[u]) % MOD;
    return f[t];
}

// Đường đi dài nhất (số cạnh) từ s tới mọi đỉnh; INT_MIN = không tới được
vector<int> longestPathDAG(int s) {
    vector<int> ord = topoKahn();
    vector<int> d(n + 1, INT_MIN);
    d[s] = 0;
    for (int u : ord) {
        if (d[u] == INT_MIN) continue;
        for (int v : adj[u]) d[v] = max(d[v], d[u] + 1);
    }
    return d;
}
```

---

## 14. Cầu và khớp (Tarjan, an toàn với đa đồ thị)

```cpp
vector<pair<int,int>> adjE[MAXN];          // (v, id cạnh); cạnh vô hướng thêm 2 chiều cùng id
int num[MAXN], low[MAXN], cntNum = 0;
bool isCut[MAXN];
vector<pair<int,int>> bridges;

// Gọi: với mỗi i có num[i] == 0 thì tarjanBridge(i, -1)
void tarjanBridge(int u, int pe) {
    num[u] = low[u] = ++cntNum;
    int child = 0;
    for (auto [v, id] : adjE[u]) {
        if (id == pe) continue;            // chỉ bỏ đúng cạnh vừa đi xuống
        if (num[v]) {
            low[u] = min(low[u], num[v]);
        } else {
            tarjanBridge(v, id);
            child++;
            low[u] = min(low[u], low[v]);
            if (low[v] > num[u]) bridges.push_back({u, v});
            if (pe != -1 && low[v] >= num[u]) isCut[u] = true;
        }
    }
    if (pe == -1 && child >= 2) isCut[u] = true;
}
```

## 15. Thành phần liên thông mạnh (SCC)

### 15.1. Tarjan

```cpp
int sccId[MAXN], sccCnt = 0;
bool onSt[MAXN];
vector<int> stk;

// Dùng chung num[], low[], cntNum ở mục 14 (reset trước khi chạy)
// Gọi: với mỗi i có num[i] == 0 thì tarjanSCC(i)
void tarjanSCC(int u) {
    num[u] = low[u] = ++cntNum;
    stk.push_back(u); onSt[u] = true;
    for (int v : adj[u]) {
        if (!num[v]) { tarjanSCC(v); low[u] = min(low[u], low[v]); }
        else if (onSt[v]) low[u] = min(low[u], num[v]);
    }
    if (low[u] == num[u]) {                // u là gốc SCC
        sccCnt++;
        while (true) {
            int x = stk.back(); stk.pop_back();
            onSt[x] = false; sccId[x] = sccCnt;
            if (x == u) break;
        }
    }
}
```

### 15.2. Kosaraju (2 lần DFS)

```cpp
vector<int> radj[MAXN];                    // đồ thị ngược: khi đọc u->v thì radj[v].push_back(u)
vector<int> orderK;
int compK[MAXN];

void dfs1(int u) {
    vis[u] = true;
    for (int v : adj[u]) if (!vis[v]) dfs1(v);
    orderK.push_back(u);
}

void dfs2(int u, int c) {
    compK[u] = c;
    for (int v : radj[u]) if (!compK[v]) dfs2(v, c);
}

int kosaraju() {
    fill(vis, vis + n + 1, false);
    fill(compK, compK + n + 1, 0);
    orderK.clear();
    for (int i = 1; i <= n; i++) if (!vis[i]) dfs1(i);
    int c = 0;
    for (int i = n - 1; i >= 0; i--) {
        int u = orderK[i];
        if (!compK[u]) dfs2(u, ++c);
    }
    return c;
}
```

### 15.3. Co đồ thị thành DAG

```cpp
vector<int> dagAdj[MAXN];

// id[] là sccId hoặc compK, c là số SCC
void buildCondensation(const int id[], int c) {
    for (int i = 1; i <= c; i++) dagAdj[i].clear();
    for (int u = 1; u <= n; u++)
        for (int v : adj[u])
            if (id[u] != id[v]) dagAdj[id[u]].push_back(id[v]);
    for (int i = 1; i <= c; i++) {         // xóa cạnh trùng
        sort(dagAdj[i].begin(), dagAdj[i].end());
        dagAdj[i].erase(unique(dagAdj[i].begin(), dagAdj[i].end()), dagAdj[i].end());
    }
}
```

---

## 16. Các bài toán trên cây

### 16.1. DFS trên cây: cha, độ sâu, kích thước cây con, bảng nhảy LCA

```cpp
const int LOG = 18;                        // 2^18 > 2*10^5
int up[MAXN][LOG], depth_[MAXN], sz[MAXN];

// Gọi: depth_[root] = 0; dfsTree(root, root);
void dfsTree(int u, int p) {
    up[u][0] = p;
    for (int k = 1; k < LOG; k++) up[u][k] = up[up[u][k - 1]][k - 1];
    sz[u] = 1;
    for (int v : adj[u]) {
        if (v == p) continue;
        depth_[v] = depth_[u] + 1;
        dfsTree(v, u);
        sz[u] += sz[v];
    }
}
```

### 16.2. LCA (Binary Lifting)

```cpp
int lca(int a, int b) {
    if (depth_[a] < depth_[b]) swap(a, b);
    int diff = depth_[a] - depth_[b];
    for (int k = 0; k < LOG; k++) if (diff >> k & 1) a = up[a][k];
    if (a == b) return a;
    for (int k = LOG - 1; k >= 0; k--)
        if (up[a][k] != up[b][k]) { a = up[a][k]; b = up[b][k]; }
    return up[a][0];
}

int distTree(int a, int b) {
    return depth_[a] + depth_[b] - 2 * depth_[lca(a, b)];
}
```

### 16.3. Đường kính cây (2 lần BFS)

```cpp
// Dùng bfs() ở mục 2
pair<int,int> farthest(int s) {
    bfs(s);
    int best = s;
    for (int i = 1; i <= n; i++) if (dist_[i] > dist_[best]) best = i;
    return {best, dist_[best]};
}

int treeDiameter() {
    int a = farthest(1).first;
    return farthest(a).second;
}
```

---

## 17. Bảng tóm tắt độ phức tạp

| Thuật toán | Độ phức tạp |
|---|---|
| BFS, DFS, đa nguồn, lưới, 0-1 BFS | O(n + m) |
| Thành phần liên thông, hai phía, chu trình | O(n + m) |
| Topo (Kahn/DFS), QHĐ trên DAG | O(n + m) |
| Cầu/khớp, SCC (Tarjan/Kosaraju) | O(n + m) |
| Dijkstra | O(m log n) |
| LCA: tiền xử lý / mỗi truy vấn | O(n log n) / O(log n) |

## 18. Checklist trước khi nộp bài

- [ ] Đồ thị vô hướng đã thêm cạnh **2 chiều** chưa?
- [ ] Nhiều test case: đã reset `adj`, `vis`, `num`, `timer_`, `cntNum`, `sccCnt` chưa?
- [ ] Đồ thị có thể **không liên thông**: đã lặp qua mọi đỉnh chưa?
- [ ] n lớn và đồ thị dạng đường dài: DFS đệ quy có nguy cơ tràn stack.
- [ ] Khoảng cách có trọng số: đã dùng `long long` chưa?
