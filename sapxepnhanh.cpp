#include <iostream>

#include <algorithm>

using namespace std;

 

int Partition(int a[], int left, int right) {

int pivot = a[right];

int i = left - 1;

 

for (int j = left; j < right; j++) {

if (a[j] <= pivot) {

i++;

swap(a[i], a[j]);

}

}

 

swap(a[i + 1], a[right]);

return i + 1;

}

 

void QuickSort(int a[], int left, int right) {

if (left < right) {

int p = Partition(a, left, right);

QuickSort(a, left, p - 1);

QuickSort(a, p + 1, right);

}

}

 

int main() {

int n;

cin >> n;

int a[1000];

 

for (int i = 0; i < n; i++)

cin >> a[i];

 

QuickSort(a, 0, n - 1);

 

for (int i = 0; i < n; i++)

cout << a[i] << " ";

return 0;

}