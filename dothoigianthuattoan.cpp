#include <iostream>

#include <vector>

#include <algorithm>

#include <chrono>

#include <cstdlib>

#include <ctime>

using namespace std;

using namespace chrono;

 

void SelectionSort(vector<int>& a) {

int n = (int)a.size();

for (int i = 0; i < n - 1; i++) {

int minIndex = i;

for (int j = i + 1; j < n; j++)

if (a[j] < a[minIndex]) minIndex = j;

swap(a[i], a[minIndex]);

}

}

 

void InsertionSort(vector<int>& a) {

int n = (int)a.size();

for (int i = 1; i < n; i++) {

int key = a[i], j = i - 1;

while (j >= 0 && a[j] > key) {

a[j + 1] = a[j];

j--;

}

a[j + 1] = key;

}

}

 

void BubbleSort(vector<int>& a) {

int n = (int)a.size();

for (int i = 0; i < n - 1; i++) {

bool swapped = false;

for (int j = 0; j < n - i - 1; j++) {

if (a[j] > a[j + 1]) {

swap(a[j], a[j + 1]);

swapped = true;

}

}

if (!swapped) break;

}

}

 

int Partition(vector<int>& a, int l, int r) {

int pivot = a[r], i = l - 1;

for (int j = l; j < r; j++) {

if (a[j] <= pivot) {

i++;

swap(a[i], a[j]);

}

}

swap(a[i + 1], a[r]);

return i + 1;

}

 

void QuickSort(vector<int>& a, int l, int r) {

if (l < r) {

int p = Partition(a, l, r);

QuickSort(a, l, p - 1);

QuickSort(a, p + 1, r);

}

}

 

template <typename F>

double Measure(const vector<int>& data, F sortFunction) {

vector<int> a = data;

auto start = high_resolution_clock::now();

sortFunction(a);

auto finish = high_resolution_clock::now();

 

// Kiem tra ket qua sau khi sap xep

if (!is_sorted(a.begin(), a.end()))

cerr << "Loi: day chua duoc sap xep!\n";

 

return duration<double, milli>(finish - start).count();

}

 

int main() {

srand((unsigned)time(nullptr));

int sizes[] = {100, 1000, 5000, 10000, 20000};

 

cout << "Thoi gian sap xep (ms)\n";

 

for (int n : sizes) {

vector<int> data(n);

for (int &x : data)

x = rand() % 100000;

 

cout << "\nSo phan tu: " << n << endl;

 

cout << "Selection Sort: "

<< Measure(data, SelectionSort) << " ms\n";

 

cout << "Insertion Sort: "

<< Measure(data, InsertionSort) << " ms\n";

 

cout << "Bubble Sort: "

<< Measure(data, BubbleSort) << " ms\n";

 

cout << "Quick Sort: "

<< Measure(data, [](vector<int>& a) {

QuickSort(a, 0, (int)a.size() - 1);

}) << " ms\n";

}

return 0;

}