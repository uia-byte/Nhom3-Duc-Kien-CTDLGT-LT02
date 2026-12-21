#include <iostream>
using namespace std;

// Su dung kieu long long de tranh tran so voi n <= 60
long long memo[65][65];

long long toHopGhiNho(int n, int k) {
    if (k == 0 || k == n) {
        return 1;
    }
    // Neu da ton tai ket qua trong bang nho thi tra ve ngay
    if (memo[n][k] != -1) {
        return memo[n][k];
    }
    // Tinh va luu ket qua vao bang nho
    memo[n][k] = toHopGhiNho(n - 1, k - 1) + toHopGhiNho(n - 1, k);
    return memo[n][k];
}

int main() {
    int n, k;
    cout << "Nhap n va k (0 <= k <= n <= 60): ";
    cin >> n >> k;
   
    if (k < 0 || k > n) {
        cout << "Du lieu khong hop le!\n";
        return 0;
    }
   
    // Khoi tao bang ghi nho gia tri -1
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= k; j++) {
            memo[i][j] = -1;
        }
    }
   
    cout << "Gia tri C(" << n << ", " << k << ") = " << toHopGhiNho(n, k) << "\n";
    return 0;
}