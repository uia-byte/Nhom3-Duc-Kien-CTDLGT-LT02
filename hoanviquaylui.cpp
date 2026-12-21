#include <iostream>
using namespace std;

int n;
int x[15];
bool daDung[15];

void inCauHinh() {
    for (int i = 1; i <= n; i++) {
        cout << x[i] << (i == n ? "" : " ");
    }
    cout << "\n";
}

void quayLui(int i) {
    for (int j = 1; j <= n; j++) {
        if (!daDung[j]) {
            x[i] = j;
            daDung[j] = true; // Ghi nhan trang thai
           
            if (i == n) {
                inCauHinh();
            } else {
                quayLui(i + 1);
            }
           
            daDung[j] = false; // Quay lui (Backtrack)
        }
    }
}

int main() {
    cout << "Nhap so nguyen duong n: ";
    cin >> n;
   
    for (int i = 1; i <= n; i++) {
        daDung[i] = false;
    }
   
    cout << "--- DANH SACH CAC HOAN VI ---\n";
    quayLui(1);
   
    return 0;
}