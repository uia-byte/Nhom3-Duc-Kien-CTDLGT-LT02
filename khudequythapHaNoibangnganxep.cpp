#include <iostream>
#include <stack>
using namespace std;

// Cau truc luu tru khung trang thai thay the Call Stack he thong
struct TrangThai {
    int soDia;       // So luong dia can chuyen trong tac vu nay
    int tenDia;      // Chi so cua dia cu the (dung khi soDia == 1)
    char nguon;
    char trungGian;
    char dich;
};

void thapHaNoiKhuDeQuy(int n, char A, char B, char C) {
    stack<TrangThai> st;
   
    // Day bai toan goc vao ngan xep
    st.push({n, n, A, B, C});
   
    long long demBuoc = 0;
   
    while (!st.empty()) {
        TrangThai curr = st.top();
        st.pop();
       
        if (curr.soDia == 1) {
            demBuoc++;
            cout << "Buoc " << demBuoc << ": Chuyen dia " << curr.tenDia
                 << " tu " << curr.nguon << " sang " << curr.dich << "\n";
        } else {
            int k = curr.soDia;
            // Day 3 tac vu con theo thu tu NGUOC LAI (LIFO)
            // 3. Chuyen k-1 dia tu trungGian sang dich
            st.push({k - 1, k - 1, curr.trungGian, curr.nguon, curr.dich});
           
            // 2. Chuyen dia lon thu k tu nguon sang dich
            st.push({1, k, curr.nguon, curr.trungGian, curr.dich});
           
            // 1. Chuyen k-1 dia tu nguon sang trungGian
            st.push({k - 1, k - 1, curr.nguon, curr.dich, curr.trungGian});
        }
    }
    cout << "Tong so buoc thuc hien: " << demBuoc << "\n";
}

int main() {
    int n;
    cout << "Nhap so luong dia n: ";
    cin >> n;
   
    cout << "--- QUA TRINH DI CHUYEN (KHU DE QUY BANG STACK) ---\n";
    thapHaNoiKhuDeQuy(n, 'A', 'B', 'C');
   
    return 0;
}