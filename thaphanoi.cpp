#include <iostream>
using namespace std;

long long demBuoc = 0;

void thapHaNoi(int n, char nguon, char trungGian, char dich) {
    if (n == 1) {
        demBuoc++;
        cout << "Buoc " << demBuoc << ": Chuyen dia 1 tu " << nguon << " sang " << dich << "\n";
        return;
    }
    // Chuyen n - 1 dia tu nguon sang trungGian
    thapHaNoi(n - 1, nguon, dich, trungGian);
   
    // Chuyen dia thu n tu nguon sang dich
    demBuoc++;
    cout << "Buoc " << demBuoc << ": Chuyen dia " << n << " tu " << nguon << " sang " << dich << "\n";
   
    // Chuyen n - 1 dia tu trungGian sang dich
    thapHaNoi(n - 1, trungGian, nguon, dich);
}

int main() {
    int n;
    cout << "Nhap so luong dia n: ";
    cin >> n;
   
    cout << "--- QUA TRINH DI CHUYEN ---\n";
    thapHaNoi(n, 'A', 'B', 'C');
    cout << "Tong so buoc thuc hien: " << demBuoc << "\n";
   
    return 0;
}