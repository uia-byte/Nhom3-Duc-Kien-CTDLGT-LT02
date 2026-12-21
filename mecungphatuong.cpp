#include <iostream>

#include <vector>

#include <algorithm>

using namespace std;

 

struct State {

int r, c, b; // hang, cot, so buc tuong da pha

};

 

int main() {

int m, n, k;

cout << "Nhap m, n, k: ";

cin >> m >> n >> k;

 

if (m <= 0 || n <= 0 || k < 0) {

cout << "Du lieu khong hop le!\n";

return 0;

}

 

vector<vector<int> > a(m, vector<int>(n));

cout << "Nhap ma tran (0: o trong, 1: tuong):\n";

for (int i = 0; i < m; ++i) {

for (int j = 0; j < n; ++j) {

cin >> a[i][j];

if (a[i][j] != 0 && a[i][j] != 1) {

cout << "Ma tran chi duoc nhap 0 hoac 1!\n";

return 0;

}

}

}

 

if (a[0][0] > k) {

cout << "KHONG TON TAI DUONG DI HOP LE\n";

return 0;

}

 

vector<vector<vector<int> > > dist(

m, vector<vector<int> >(n, vector<int>(k + 1, -1)));

 

vector<vector<vector<State> > > parent(

m, vector<vector<State> >(n, vector<State>(k + 1, {-1, -1, -1})));

 

// Hang doi FIFO: vector va chi so head, khong dung std::queue

vector<State> q;

int head = 0;

 

int startB = a[0][0];

dist[0][0][startB] = 0;

q.push_back({0, 0, startB});

 

const int dr[4] = {-1, 1, 0, 0};

const int dc[4] = {0, 0, -1, 1};

State finish = {-1, -1, -1};

 

while (head < (int)q.size()) {

State cur = q[head++];

 

if (cur.r == m - 1 && cur.c == n - 1) {

finish = cur;

break;

}

 

for (int d = 0; d < 4; ++d) {

int nr = cur.r + dr[d];

int nc = cur.c + dc[d];

 

if (nr < 0 || nr >= m || nc < 0 || nc >= n)

continue;

 

int nb = cur.b + a[nr][nc];

if (nb > k) continue;

 

if (dist[nr][nc][nb] == -1) {

dist[nr][nc][nb] = dist[cur.r][cur.c][cur.b] + 1;

parent[nr][nc][nb] = cur;

q.push_back({nr, nc, nb});

}

}

}

 

if (finish.r == -1) {

cout << "KHONG TON TAI DUONG DI HOP LE\n";

return 0;

}

 

vector<State> path;

State cur = finish;

while (cur.r != -1) {

path.push_back(cur);

if (cur.r == 0 && cur.c == 0 && cur.b == startB)

break;

cur = parent[cur.r][cur.c][cur.b];

}

reverse(path.begin(), path.end());

 

cout << "\nSo buoc di ngan nhat: "

<< dist[finish.r][finish.c][finish.b] << '\n';

cout << "So buc tuong da pha: " << finish.b << '\n';

cout << "Duong di (hang, cot):\n";

for (int i = 0; i < (int)path.size(); ++i) {

cout << "(" << path[i].r << ", " << path[i].c << ")";

if (i + 1 < (int)path.size()) cout << " -> ";

}

cout << '\n';

 

vector<vector<char> > display(m, vector<char>(n, ' '));

for (int i = 0; i < m; ++i)

for (int j = 0; j < n; ++j)

display[i][j] = (a[i][j] == 1 ? '#' : '.');

 

for (int i = 1; i + 1 < (int)path.size(); ++i)

display[path[i].r][path[i].c] = '*';

display[0][0] = 'S';

display[m - 1][n - 1] = 'T';

 

cout << "\nMe cung sau khi danh dau duong di:\n";

for (int i = 0; i < m; ++i) {

for (int j = 0; j < n; ++j)

cout << display[i][j] << ' ';

cout << '\n';

}

return 0;

}