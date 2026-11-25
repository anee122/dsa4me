#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Sinh tập con k phần tử liền trước (1 <= a[i] <= n)
bool prevSubset(vector<int>& a, int n) {
    int k = (int)a.size();
    int i = k - 1;
    while (i >= 0) {
        int minAllowed = (i == 0) ? 1 : a[i - 1] + 1;
        if (a[i] > minAllowed) break;
        --i;
    }
    if (i < 0) {
        for (int j = 0; j < k; ++j) a[j] = n - k + 1 + j;
        return false; // Đang ở tập đầu tiên
    }
    --a[i];
    for (int j = i + 1; j < k; ++j) {
        a[j] = n - k + 1 + j;
    }
    return true;
}

// Sinh hoán vị liền trước (tương đương prev_permutation)
bool prevPerm(vector<int>& p) {
    int n = (int)p.size();
    int i = n - 2;
    while (i >= 0 && p[i] <= p[i + 1]) --i;
    if (i < 0) {
        reverse(p.begin(), p.end());
        return false; // Đang ở hoán vị đầu tiên
    }
    int j = n - 1;
    while (p[j] >= p[i]) --j;
    swap(p[i], p[j]);
    reverse(p.begin() + i + 1, p.end());
    return true;
}

int main() {
    vector<int> sub = {1, 3, 4};
    prevSubset(sub, 5);
    for (int x : sub) cout << x << " "; // 1 2 5
    cout << "\n";

    vector<int> perm = {1, 3, 2, 4};
    prevPerm(perm);
    for (int x : perm) cout << x << " "; // 1 2 4 3
    cout << "\n";
    return 0;
}