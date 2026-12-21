#include <iostream>

#include <string>

#include <sstream>

#include <stdexcept>

#include <cctype>

using namespace std;

 

// 1. NGAN XEP BANG MANG

template <class T>

class StackArray {

private:

T a[1000];

int top;

 

public:

StackArray() { top = -1; }

 

bool empty() {

return top == -1;

}

 

void push(T x) {

if (top == 999)

throw runtime_error("Ngan xep day!");

a[++top] = x;

}

 

T pop() {

if (empty())

throw runtime_error("Ngan xep rong!");

return a[top--];

}

 

T peek() {

if (empty())

throw runtime_error("Ngan xep rong!");

return a[top];

}

};

 

// 2. NGAN XEP BANG DANH SACH LIEN KET

template <class T>

struct Node {

T data;

Node<T>* next;

};

 

template <class T>

class StackLinked {

private:

Node<T>* top;

 

public:

StackLinked() { top = NULL; }

 

bool empty() {

return top == NULL;

}

 

void push(T x) {

Node<T>* p = new Node<T>;

p->data = x;

p->next = top;

top = p;

}

 

T pop() {

if (empty())

throw runtime_error("Ngan xep rong!");

 

Node<T>* p = top;

T x = p->data;

top = top->next;

delete p;

return x;

}

 

T peek() {

if (empty())

throw runtime_error("Ngan xep rong!");

return top->data;

}

 

~StackLinked() {

while (!empty())

pop();

}

};

 

// 3. DO UU TIEN TOAN TU

int priority(string op) {

if (op == "+" || op == "-") return 1;

if (op == "*" || op == "/") return 2;

return 0;

}

 

// 4. CHUYEN TRUNG TO SANG HAU TO

string infixToPostfix(string s) {

StackArray<string> st;

string result = "";

 

for (int i = 0; i < (int)s.length(); i++) {

if (isspace((unsigned char)s[i]))

continue;

 

// Doc mot so co nhieu chu so

if (isdigit((unsigned char)s[i])) {

while (i < (int)s.length() &&

isdigit((unsigned char)s[i])) {

result += s[i];

i++;

}

result += " ";

i--;

}

else if (s[i] == '(') {

st.push("(");

}

else if (s[i] == ')') {

while (!st.empty() && st.peek() != "(")

result += st.pop() + " ";

 

if (st.empty())

throw runtime_error("Ngoac khong hop le!");

 

st.pop();

}

else if (s[i] == '+' || s[i] == '-' ||

s[i] == '*' || s[i] == '/') {

string op(1, s[i]);

 

while (!st.empty() && st.peek() != "(" &&

priority(st.peek()) >= priority(op)) {

result += st.pop() + " ";

}

st.push(op);

}

else {

throw runtime_error("Ky tu khong hop le!");

}

}

 

while (!st.empty()) {

if (st.peek() == "(")

throw runtime_error("Ngoac khong hop le!");

result += st.pop() + " ";

}

 

return result;

}

 

// 5. THUC HIEN PHEP TOAN

double calculate(double a, double b, string op) {

if (op == "+") return a + b;

if (op == "-") return a - b;

if (op == "*") return a * b;

 

if (op == "/") {

if (b == 0)

throw runtime_error("Khong the chia cho 0!");

return a / b;

}

 

throw runtime_error("Toan tu khong hop le!");

}

 

// 6. DINH GIA BIEU THUC HAU TO

double evaluatePostfix(string s) {

StackArray<double> st;

stringstream ss(s);

string token;

 

while (ss >> token) {

if (isdigit((unsigned char)token[0])) {

st.push(stod(token));

}

else {

double b = st.pop();

double a = st.pop();

st.push(calculate(a, b, token));

}

}

 

double result = st.pop();

 

if (!st.empty())

throw runtime_error("Bieu thuc khong hop le!");

 

return result;

}

 

// 7. HAM MAIN

int main() {

StackArray<int> s1;

StackLinked<int> s2;

 

s1.push(10);

s1.push(20);

s1.push(30);

 

s2.push(10);

s2.push(20);

s2.push(30);

 

cout << "STACK BANG MANG: " << s1.pop() << endl;

cout << "STACK BANG DANH SACH LIEN KET: "

<< s2.pop() << endl;

 

string expression;

cout << "\nNhap bieu thuc trung to: ";

getline(cin, expression);

 

try {

string postfix = infixToPostfix(expression);

cout << "Bieu thuc hau to: " << postfix << endl;

 

double result = evaluatePostfix(postfix);

cout << "Gia tri bieu thuc: " << result << endl;

}

catch (exception& e) {

cout << "Loi: " << e.what() << endl;

}

 

return 0;

}